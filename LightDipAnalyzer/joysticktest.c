#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

const int MAX_LENGTH = 1024;
char *pointer = "0\n";
static void sleepForMs(long long delayInMs);

// int main() 
// {
 
//     sleepForMs(300);
//    while(1)
//    {    
      
//         double x = Joystick_readX();
//         double y = Joystick_readY();
      
//         printf("x value is %lf\n", x);
//         printf("y value is %lf\n", y);
  
    
//         sleepForMs(300);
        
//    }

    
        
    
//     return 0;
// }

double Joystick_readX()
{
    FILE * f = fopen("/sys/bus/iio/devices/iio:device0/in_voltage2_raw",  "r"); 
    if (f == NULL) //if the file cannot be opened exit program and print error.
    {
        printf("ERROR: Unable to open file (%s) for read\n", "/sys/class/gpio/gpio72/value");
        exit(-1);
    }
    sleepForMs(5);
    char buff[MAX_LENGTH];
    fgets(buff, MAX_LENGTH, f); //read content pin file
    sleepForMs(10);
    fclose(f); //close file
    //printf(buff);
    //return (atof(buff) * -1 + 4095);
    return atof(buff); 
}

double Joystick_readY()
{
    FILE * f = fopen("/sys/bus/iio/devices/iio:device0/in_voltage3_raw",  "r"); 
    if (f == NULL) //if the file cannot be opened exit program and print error.
    {
        printf("ERROR: Unable to open file (%s) for read\n", "/sys/class/gpio/gpio72/value");
        exit(-1);
    }
    sleepForMs(5);
    char buff[MAX_LENGTH];
    fgets(buff, MAX_LENGTH, f); //read content pin file
    sleepForMs(10);
    fclose(f); //close file
    //printf(buff);
    return atof(buff);
}



static void sleepForMs(long long delayInMs)
{
    const long long NS_PER_MS = 1000 * 1000;
    const long long NS_PER_SECOND = 1000000000;
    long long delayNs = delayInMs * NS_PER_MS;
    int seconds = delayNs / NS_PER_SECOND;
    int nanoseconds = delayNs % NS_PER_SECOND;
    struct timespec reqDelay = {seconds, nanoseconds};
    nanosleep(&reqDelay, (struct timespec *) NULL);
}

