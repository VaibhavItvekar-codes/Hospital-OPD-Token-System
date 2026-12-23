
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#include "structures.h"

#include "functions.h"

extern MYSQL *conn;

void loadDoctors(struct Doctor doctors[], int *doctorCount)
{
    MYSQL_RES *result;
    MYSQL_ROW row;

    *doctorCount = 0;

    if (mysql_query(conn,
        "SELECT doctor_id, name, specialization FROM doctors"))
    {
        printf("Error loading doctors: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Error retrieving doctor data.\n");
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        if (*doctorCount >= MAX_DOCTORS)
        {
            printf("Maximum doctor limit reached.\n");
            break;
        }

        doctors[*doctorCount].id = atoi(row[0]);

        snprintf(doctors[*doctorCount].name,
                 sizeof(doctors[*doctorCount].name),
                 "%s", row[1] ? row[1] : "");

        snprintf(doctors[*doctorCount].specialization,
                 sizeof(doctors[*doctorCount].specialization),
                 "%s", row[2] ? row[2] : "");

        doctors[*doctorCount].front = NULL;
        doctors[*doctorCount].rear = NULL;
        doctors[*doctorCount].seenToday = 0;

        (*doctorCount)++;
    }

    mysql_free_result(result);

    printf("%d doctors loaded successfully.\n", *doctorCount);
}


void displayDoctors(struct Doctor doctors[], int doctorCount)
{
    int i;

    printf("\n========== DOCTOR LIST ==========\n");

    if (doctorCount == 0)
    {
        printf("No doctors available.\n");
        return;
    }

    for (i = 0; i < doctorCount; i++)
    {
        printf("\nDoctor ID      : %d\n", doctors[i].id);
        printf("Doctor Name    : %s\n", doctors[i].name);
        printf("Specialization : %s\n", doctors[i].specialization);
    }

    printf("\n=================================\n");
}
