#include "sample.h"
#include "analysis.h"
#include "LED_Matrix.h"
#include "joysticktest.h"
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define RUNTIME_SECONDS 10 //how long the program should run for (in seconds)

const int MAX_LENGTH1 = 1024;
char *pointer1 = "0\n";
void setup_GPIO();
int read_GPIO();
static void runCommand(char* command);

int main(){
    
    
    Sampler_startSampling();
    Analysis_startAnalysis();
    sleep(1);
    while(1)
    {
        if(read_GPIO() == 0)
        {
            break;
        }

        if (Joystick_readX() < 500 ) // up
        {
            displayDouble(getMaxVol());

        }
        else if (Joystick_readX() > 4000) //down
        {
            displayDouble(getMinVol());
        }
        else if (Joystick_readY() < 500) //right
        {
            displayDouble(getMaxTime());
        }
        else if (Joystick_readY() > 4000) //left
        {
            displayDouble(getMinTime());
        }
        else // center
        {
            displayInteger(getDips());
        }

    }
    Analysis_stopAnalysis();
    Sampler_stopSampling();
    


}

void setup_GPIO() //configures the user button by exporting pin 72 and setting it as input.
{
    sleep(.3);
    runCommand("config-pin p8.43 gpio");
    sleep(.3);
    runCommand("echo in > /sys/class/gpio/gpio72/direction");
    sleep(.3);
    runCommand("config-pin p9.11 gpio");
    sleep(.3);
    runCommand("echo in > /sys/class/gpio/gpio30/direction");
    sleep(.3);
}

int read_GPIO() //reads the value of the gpio pin by opening the file and comparing the read value with 0\n
{
    FILE * f = fopen("/sys/class/gpio/gpio72/value",  "r"); //open file
    if (f == NULL) //if the file cannot be opened exit program and print error.
    {
        printf("ERROR: Unable to open file (%s) for read\n", "/sys/class/gpio/gpio72/value");
        exit(-1);
    }
    sleep(.005);
    char buff[MAX_LENGTH1];
    fgets(buff, MAX_LENGTH1, f); //read content pin file
    sleep(1.0050);
    fclose(f); //close file
    return strcmp(buff, pointer1); //if 0\n is read return 0 otherwise return 1 (gpio pin is active low so 0 = pressed)
}

static void runCommand(char* command)
{
    // Execute the shell command (output into pipe)
    FILE *pipe = popen(command, "r");
    // Ignore output of the command; but consume it
    // so we don't get an error when closing the pipe.
    char buffer[1024];
    while (!feof(pipe) && !ferror(pipe)) {
    if (fgets(buffer, sizeof(buffer), pipe) == NULL)
    break;
    // printf("--> %s", buffer); // Uncomment for debugging
    }
    // Get the exit code from the pipe; non-zero is an error:
    int exitCode = WEXITSTATUS(pclose(pipe));
    if (exitCode != 0) {
    perror("Unable to execute command:");
    printf(" command: %s\n", command);
    printf(" exit code: %d\n", exitCode);
    }
}