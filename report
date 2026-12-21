#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

#include "structures.h"
#include "functions.h"
extern MYSQL *conn;
// Count patients seen by a doctor today
int countPatientsSeenToday(int doctorId)
{
    char query[300];

    MYSQL_RES *result;
    MYSQL_ROW row;

    int count = 0;

    snprintf(query, sizeof(query),
        "SELECT COUNT(*) FROM tokens "
        "WHERE doctor_id = %d "
        "AND status = 'DONE' "
        "AND visit_date = CURDATE()",
        doctorId);

    if (mysql_query(conn, query))
    {
        printf("Error counting patients: %s\n", mysql_error(conn));
        return 0;
    }

    result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Error retrieving report data.\n");
        return 0;
    }

    row = mysql_fetch_row(result);

    if (row != NULL && row[0] != NULL)
    {
        count = atoi(row[0]);
    }

    mysql_free_result(result);

    return count;
}


// Sort doctors using Insertion Sort
void insertionSortDoctors(struct Doctor doctors[], int doctorCount)
{
    int i, j;
    struct Doctor key;

    for (i = 1; i < doctorCount; i++)
    {
        key = doctors[i];
        j = i - 1;

        while (j >= 0 &&
               doctors[j].seenToday < key.seenToday)
        {
            doctors[j + 1] = doctors[j];
            j--;
        }

        doctors[j + 1] = key;
    }
}


// Generate daily doctor report
void generateReport( struct Doctor doctors[],int doctorCount)
{
    int i;

    if (doctorCount == 0)
    {
        printf("\nNo doctors available for report.\n");
        return;
    }

    for (i = 0; i < doctorCount; i++)
    {
        doctors[i].seenToday =
            countPatientsSeenToday(doctors[i].id);
    }

    insertionSortDoctors(doctors, doctorCount);

    printf("\n========================================\n");
    printf("          DAILY DOCTOR REPORT\n");
    printf("========================================\n");

    printf("%-10s %-20s %-15s\n",
           "Doctor ID", "Doctor Name", "Patients Seen");

    printf("----------------------------------------\n");

    for (i = 0; i < doctorCount; i++)
    {
        printf("%-10d %-20s %-15d\n",
               doctors[i].id,
               doctors[i].name,
               doctors[i].seenToday);
    }

    printf("========================================\n");
}
