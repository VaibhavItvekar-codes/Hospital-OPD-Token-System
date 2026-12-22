#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>
#include "structures.h"

#include "functions.h"
extern MYSQL *conn;
struct Visit *loadHistory( int patientId)
{
    struct Visit *head = NULL;

    char query[500];

    snprintf(query, sizeof(query),
        "SELECT t.token_no, t.visit_date, "
        "d.name, t.notes "
        "FROM tokens t "
        "JOIN doctors d ON t.doctor_id = d.doctor_id "
        "WHERE t.patient_id = %d "
        "AND t.status = 'DONE' "
        "ORDER BY t.visit_date ASC, t.token_no ASC",
        patientId);

    if (mysql_query(conn, query) != 0)
    {
        printf("History loading error: %s\n",
               mysql_error(conn));
        return NULL;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL)
    {
        printf("Unable to get history result.\n");
        return NULL;
    }

    MYSQL_ROW row;

    while ((row = mysql_fetch_row(result)) != NULL)
    {
        struct Visit *newNode =
            malloc(sizeof(struct Visit));

        if (newNode == NULL)
        {
            printf("Memory allocation failed.\n");
            mysql_free_result(result);
            freeHistory(head);
            return NULL;
        }

        newNode->tokenNo = atoi(row[0]);

        snprintf(newNode->date,
                 sizeof(newNode->date),
                 "%s",
                 row[1] ? row[1] : "");

        snprintf(newNode->doctorName,
                 sizeof(newNode->doctorName),
                 "%s",
                 row[2] ? row[2] : "");

        snprintf(newNode->notes,
                 sizeof(newNode->notes),
                 "%s",
                 row[3] ? row[3] : "");

        // Insert at beginning
        newNode->next = head;
        head = newNode;
    }

    mysql_free_result(result);

    return head;
}


void displayHistory(struct Visit *head)
{
    if (head == NULL)
    {
        printf("No visit history found.\n");
        return;
    }

    printf("\n========== PATIENT VISIT HISTORY ==========\n");

    while (head != NULL)
    {
        printf("\nToken Number : %d", head->tokenNo);
        printf("\nVisit Date   : %s", head->date);
        printf("\nDoctor Name  : %s", head->doctorName);
        printf("\nDoctor Notes : %s\n", head->notes);

        printf("-------------------------------------------\n");

        head = head->next;
    }
}


void freeHistory(struct Visit *head)
{
    struct Visit *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;

        free(temp);
    }
}
