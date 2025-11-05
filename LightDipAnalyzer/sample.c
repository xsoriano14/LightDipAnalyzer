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

#define A2D_FILE_VOLTAGE1 "/sys/bus/iio/devices/iio:device0/in_voltage1_raw"
#define A2D_VOLTAGE_REF_V 1.8
#define A2D_MAX_READING 4095

#define BUFFER_SIZE 2000

static samplerDatapoint_t buffer[BUFFER_SIZE];
static pthread_t thread_id;
static pthread_mutex_t mutex;
static int totalNumSamples = 0;
static int writePosition = 0;

//HELPER FUNCTIONS

static double getVoltageReading()
{

	// Open file
	FILE *f = fopen(A2D_FILE_VOLTAGE1, "r");
	if (!f) {
		printf("ERROR: Unable to open voltage input file. Cape loaded?\n");
		printf(" Check /boot/uEnv.txt for correct options.\n");
		exit(-1);
	}

	// Get reading
	int a2dReading = 0;
	int itemsRead = fscanf(f, "%d", &a2dReading);
	if (itemsRead <= 0) {
		printf("ERROR: Unable to read values from voltage input file.\n");
		exit(-1);
	}

    double voltage = (((double)a2dReading)/A2D_MAX_READING)*A2D_VOLTAGE_REF_V;

	// Close file
	fclose(f);
	return voltage;
}

static long long getTimeInNS() {
    struct timespec spec;
    clock_gettime(CLOCK_REALTIME, &spec);
    long long seconds = spec.tv_sec;
    long long nanoSeconds = seconds * 1000000000LL + spec.tv_nsec;
    //long long milliSeconds = seconds * 1000 + nanoSeconds / 1000000;
    return nanoSeconds;
}

static void* samplingFunction(void* arg)
{   
    while(true)
    {
        if(writePosition > BUFFER_SIZE - 1){
            printf("Buffer exceeded\n");
        } else {
            buffer[writePosition].sampleInV = getVoltageReading();
            buffer[writePosition].timestampInNanoS = getTimeInNS();
            writePosition += 1;
            totalNumSamples += 1;
            sleep(0.001);
        }
    }
    return NULL;
}

void Sampler_startSampling(void)
{
    pthread_create(&thread_id, NULL, samplingFunction, NULL);
    pthread_mutex_init(&mutex, NULL);
}

samplerDatapoint_t* Sampler_extractAllValues(int *length)
{
    pthread_mutex_lock(&mutex);
    *length = writePosition;
    samplerDatapoint_t* arr = (samplerDatapoint_t *)malloc((*length) * sizeof(samplerDatapoint_t));
    int i;
    for (i = 0; i < (*length); i++){
        arr[i] = buffer[i];
        buffer[i].timestampInNanoS = 0;
        buffer[i].timestampInNanoS = 0;
    }
    writePosition = 0;
    //clear the buffer?
    pthread_mutex_unlock(&mutex);
    return arr;
}

void Sampler_stopSampling(void)
{
    pthread_cancel(thread_id);
    pthread_mutex_destroy(&mutex);
}

int Sampler_getNumSamplesInHistory()
{
    return writePosition + 1;
}

long long Sampler_getNumSamplesTaken(void)
{
    return totalNumSamples;
}
