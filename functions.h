#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <mysql.h>
#include "structures.h"

void clearInput();
void readLine(char str[], int size);

// BST functions
struct Patient *insertPatient(struct Patient *root, struct Patient p);
struct Patient *searchPatient(struct Patient *root, int id);
void displayPatient(struct Patient *p);
void freePatientTree(struct Patient *root);

// Patient functions
int registerPatient( struct Patient **root);
void loadPatients( struct Patient **root);

// Doctor functions
void loadDoctors( struct Doctor doctors[], int *doctorCount);
void displayDoctors(struct Doctor doctors[], int doctorCount);

// Queue functions
void enqueueToken(struct Doctor *d, int tokenNo, int patientId);
void displayDoctorQueue( struct Doctor *d);
void displayAllQueues( struct Doctor doctors[], int doctorCount);
int findDoctorIndex(struct Doctor doctors[], int doctorCount, int doctorId);
void loadWaitingTokens( struct Doctor doctors[], int doctorCount);

// Booking functions
void bookToken( struct Patient *root,
               struct Doctor doctors[], int doctorCount);

// Token functions
int dequeueToken(struct Doctor *d);
int cancelToken( struct Doctor *d, int tokenNo);
int callNextPatient( struct Doctor *d);

// History functions
struct Visit *loadHistory( int patientId);
void displayHistory(struct Visit *history);
void freeHistory(struct Visit *history);

// Report functions
void generateReport( struct Doctor doctors[], int doctorCount);

#endif