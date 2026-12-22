#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"

#include "functions.h"
extern MYSQL *conn;

int dequeueToken(struct Doctor *d)
{
    if (d->front == NULL)
        return -1;

    struct Token *temp = d->front;

    int tokenNo = temp->tokenNo;

    d->front = d->front->next;

    if (d->front == NULL)
        d->rear = NULL;

    free(temp);

    return tokenNo;
}

int cancelToken(
                struct Doctor *d,
                int tokenNo)
{
    struct Token *current = d->front;
    struct Token *previous = NULL;

    // Search for token
    while (current != NULL &&
           current->tokenNo != tokenNo)
    {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
    {
        printf("Token not found in queue.\n");
        return 0;
    }

    char query[200];

    snprintf(query, sizeof(query),
        "UPDATE tokens SET status='CANCELLED' "
        "WHERE token_no=%d AND doctor_id=%d "
        "AND status='WAITING'",
        tokenNo, d->id);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }

    if (mysql_affected_rows(conn) == 0)
    {
        printf("Token was not cancelled in database.\n");
        return 0;
    }

    if (previous == NULL)
        d->front = current->next;
    else
        previous->next = current->next;

    if (current == d->rear)
        d->rear = previous;

    if (d->front == NULL)
        d->rear = NULL;

    free(current);

    printf("Token %d cancelled successfully.\n", tokenNo);

    return 1;
}

int saveDoctorNote(int tokenNo,const char *notes)
{
    char escapedNotes[401];
    char query[600];

    mysql_real_escape_string(
        conn,
        escapedNotes,
        notes,
        strlen(notes)
    );

    snprintf(query, sizeof(query),
        "UPDATE tokens SET status='DONE', notes='%s' "
        "WHERE token_no=%d AND status='WAITING'",
        escapedNotes, tokenNo);

    if (mysql_query(conn, query) != 0)
    {
        printf("Database error: %s\n", mysql_error(conn));
        return 0;
    }

    if (mysql_affected_rows(conn) == 0)
    {
        printf("Token could not be marked DONE.\n");
        return 0;
    }

    return 1;
}


int callNextPatient(struct Doctor *d )
{
    if (d->front == NULL)
    {
        printf("No patients waiting.\n");
        return -1;
    }

    int tokenNo = d->front->tokenNo;

    printf("Calling Token: %d\n", tokenNo);

    char notes[100];
    
    printf(" Enter the note for patient : ");

    readLine(notes , sizeof(notes));

    if (!saveDoctorNote(tokenNo, notes))
        return -1;

    dequeueToken(d);

    d->seenToday++;

    printf("Patient visit completed.\n");

    return tokenNo;
}
