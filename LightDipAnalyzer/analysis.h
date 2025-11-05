#ifndef ANALYSIS_H_
#define ANALYSIS_H_

// Begin/end the analysis thread 
void Analysis_startAnalysis(void);
void Analysis_stopAnalysis(void);

double getMinVol();
double getMaxVol();

double getMinTime();
double getMaxTime();

int getDips();




//Getters for each statistic



#endif