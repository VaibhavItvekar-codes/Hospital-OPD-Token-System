#ifndef STRUCTURES_H
#define STRUCTURES_H

#define MAX_DOCTORS 100
#define MAX_PATIENTS 1000


struct Patient
{
    int id;
    char name[50];
    int age;
    char phone[20];

    struct Patient *left;
    struct Patient *right;
};

struct Token
{
    int tokenNo;
    int patientId;

    struct Token *next;
};

struct Doctor
{
    int id;
    char name[50];
    char specialization[30];

    struct Token *front;
    struct Token *rear;

    int seenToday;
};

struct Visit
{
    int tokenNo;
    char date[11];
    char doctorName[50];
    char notes[200];

    struct Visit *next;
};

#endif
