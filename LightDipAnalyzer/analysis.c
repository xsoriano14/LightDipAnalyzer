#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <time.h>
#include <pthread.h>
#include "sample.h"
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "analysis.h"

#define MAXIMUM_SAMPLE_VOLTAGE 1.8;
#define THRESHOLD 0.1
#define HYSTERESIS 0.03

//Variables needed for thread
static pthread_t thread_id;
static pthread_mutex_t mutex;
//Stats needed for analysis
static int numSamplesLastSecond; //Done
static double avgSampleV; //Done
static double minV; //Done
static double maxV; //Done
static int numDipsLastSecond = 0;
static double minTimeBetweenSamplesMS = 100000.0; //DONE
static double maxTimeBetweenSamplesMS = 0; //DONE
static double avgTimeBetweenSamplesMS; //DONE
//Variables needed to compute the average time between samples
static long long int lastSampleTimeStampNS;
static double timeBetweenSamplesTotalMS = 0;
static int totalNumTimeDiff = 0; //Used for computing average time between samples
static bool firstSampling = true;
//Variables needed for dips
static bool isDipping = false;

//Computes all stats at once (for performance)
static void computeAllStats(samplerDatapoint_t arr[], int size)
{
    numSamplesLastSecond = size;
    double currentSampleV;
    long long int timeDiffNS;
    double timeDiffMS;
    int i = 0;
    numDipsLastSecond = 0;
    if(firstSampling){
        currentSampleV = arr[0].sampleInV;
        maxV = currentSampleV;
        minV = currentSampleV;
        avgSampleV = currentSampleV;
        
        lastSampleTimeStampNS = arr[0].timestampInNanoS;
        i = 1;
        firstSampling = false;
    }
    for (; i < size; i++){
        currentSampleV = arr[i].sampleInV;

        if (!isDipping && (currentSampleV < avgSampleV - THRESHOLD)){
            isDipping = true;
            numDipsLastSecond += 1;
        } else if (isDipping && (currentSampleV > avgSampleV + THRESHOLD + HYSTERESIS)){
            isDipping = false;
        }

        timeDiffNS = arr[i].timestampInNanoS - lastSampleTimeStampNS;
        timeDiffMS = ((double)timeDiffNS)/1000000LL;
        /*
        printf("current: %lld, prev: %lld, difference: %lld\n", arr[i].timestampInNanoS, lastSampleTimeStampNS, timeDiffNS);
        if(timeDiffNS <= 0){
            printf("NS Overflow: %lldns\n", timeDiffNS);
        }
        if(timeDiffMS <= 0){
            printf("MS Overflow: %fms\n", timeDiffMS);
        }
        */

        //printf("%fV\n", currentSampleV); was for debug purposes

        lastSampleTimeStampNS = arr[i].timestampInNanoS;
        timeBetweenSamplesTotalMS += timeDiffMS;
        totalNumTimeDiff += 1;


        avgSampleV = 0.001*currentSampleV + 0.999*avgSampleV;
        if(currentSampleV > maxV){
            maxV = currentSampleV;
        }
        if (currentSampleV < minV){
            minV = currentSampleV;
        }

        if(timeDiffMS > maxTimeBetweenSamplesMS){
            maxTimeBetweenSamplesMS = timeDiffMS;
        }
        if (timeDiffMS < minTimeBetweenSamplesMS){
            minTimeBetweenSamplesMS = timeDiffMS;
        }
    }
    avgTimeBetweenSamplesMS = timeBetweenSamplesTotalMS/(double)totalNumTimeDiff;
}

static void printStats(){
    printf("Interval ms (%.2f, %.2f) avg=%.2f\n", minTimeBetweenSamplesMS, maxTimeBetweenSamplesMS, avgTimeBetweenSamplesMS);
    printf("Samples V (%.2f, %.2f) avg=%.2f\n", minV, maxV, avgSampleV);
    printf("# Dips: %d\n", numDipsLastSecond);
    printf("# Samples: %d\n", numSamplesLastSecond);
}

static long long int getTimeInNS() {
    struct timespec spec;
    clock_gettime(CLOCK_REALTIME, &spec);
    long long int seconds = spec.tv_sec;
    long long int nanoSeconds = seconds * 1000000000LL + spec.tv_nsec;
    //long long milliSeconds = seconds * 1000 + nanoSeconds / 1000000;
    return nanoSeconds;
}

static void* analysisFunction(void* arg)
{
    long long int startTimeNS = getTimeInNS();
    long long int currentTimeNS;
    samplerDatapoint_t* currentSamples;
    int length;
    while(true){
        currentTimeNS = getTimeInNS();
        //printf("Time elapsed: %lld\n", currentTimeNS - startTimeNS);
        if (currentTimeNS - startTimeNS >= 1e9) //If 1 second has passed
        {   
            currentSamples = Sampler_extractAllValues(&length);
            computeAllStats(currentSamples, length);
            printStats();
            free(currentSamples);
            startTimeNS = currentTimeNS;
        }
    }
    return NULL;
}

void Analysis_startAnalysis(void)
{
    pthread_create(&thread_id, NULL, analysisFunction, NULL);
    pthread_mutex_init(&mutex, NULL);
}

void Analysis_stopAnalysis(void)
{
    pthread_cancel(thread_id);
    pthread_mutex_destroy(&mutex);
}

double getMinVol()
{
    return minV;
}

double getMaxVol()
{
    return maxV;
}

double getMinTime()
{
    return minTimeBetweenSamplesMS;
}

double getMaxTime()
{
    return maxTimeBetweenSamplesMS;
}

int getDips()
{
    return numDipsLastSecond;
}