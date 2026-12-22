
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#include "structures.h"

#include "functions.h"

// Add a token at the end of doctor's queue
void enqueueToken(struct Doctor *d, int tokenNo, int patientId)
{
    struct Token *newToken;

    newToken = (struct Token *)malloc(sizeof(struct Token));

    if (newToken == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newToken->tokenNo = tokenNo;
    newToken->patientId = patientId;
    newToken->next = NULL;

    // If queue is empty
    if (d->front == NULL)
    {
        d->front = newToken;
        d->rear = newToken;
    }
    else
    {
        d->rear->next = newToken;
        d->rear = newToken;
    }
}


// Display one doctor's queue
void displayDoctorQueue(struct Doctor *d)
{
    struct Token *temp;
    MYSQL_RES *result;
    MYSQL_ROW row;
    char query[200];

    temp = d->front;

    printf("\nDoctor: %s\n", d->name);
    printf("----------------------------------\n");

    if (temp == NULL)
    {
        printf("No patients waiting.\n");
        return;
    }

    printf("%-12s %-12s %-20s\n",
           "Token No", "Patient ID", "Patient Name");

    while (temp != NULL)
    {
        snprintf(query, sizeof(query),
                 "SELECT name FROM patients WHERE patient_id = %d",
                 temp->patientId);

        printf("%-12d %-12d ",
               temp->tokenNo, temp->patientId);

        if (mysql_query(conn, query) == 0)
        {
            result = mysql_store_result(conn);

            if (result != NULL)
            {
                row = mysql_fetch_row(result);

                if (row != NULL)
                    printf("%-20s\n", row[0]);
                else
                    printf("Unknown patient\n");

                mysql_free_result(result);
            }
            else
            {
                printf("Unknown patient\n");
            }
        }
        else
        {
            printf("Database error\n");
        }

        temp = temp->next;
    }

    printf("----------------------------------\n");
}


// Display queues of all doctors
void displayAllQueues(struct Doctor doctors[],int doctorCount)
{
    int i;

    if (doctorCount == 0)
    {
        printf("\nNo doctors available.\n");
        return;
    }

    printf("\n========== ALL DOCTOR QUEUES ==========\n");

    for (i = 0; i < doctorCount; i++)
    {
        displayDoctorQueue(&doctors[i]);
    }
}


// Find doctor position in array
int findDoctorIndex(struct Doctor doctors[],int doctorCount,int doctorId)
{
    int i;

    for (i = 0; i < doctorCount; i++)
    {
        if (doctors[i].id == doctorId)
            return i;
    }

    return -1;
}


// Load waiting tokens from database at startup
void loadWaitingTokens(struct Doctor doctors[],int doctorCount)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    int doctorId;
    int patientId;
    int tokenNo;
    int index;

    if (mysql_query(conn,
        "SELECT token_no, patient_id, doctor_id "
        "FROM tokens "
        "WHERE status = 'WAITING' "
        "ORDER BY token_no"))
    {
        printf("Error loading waiting tokens: %s\n",
               mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Error retrieving waiting tokens.\n");
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        tokenNo = atoi(row[0]);
        patientId = atoi(row[1]);
        doctorId = atoi(row[2]);

        index = findDoctorIndex(doctors, doctorCount, doctorId);

        if (index != -1)
        {
            enqueueToken(&doctors[index], tokenNo, patientId);
        }
    }

    mysql_free_result(result);

    printf("Waiting tokens loaded successfully.\n");
}
