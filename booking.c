
#include <stdio.h>
#include <stdlib.h>
#include <mysql.h>

#include "structures.h"
extern MYSQL *conn;
#include "functions.h"

// Book a new OPD token
void bookToken(struct Patient *root,struct Doctor doctors[],int doctorCount)
{
    int patientId;
    int doctorId;
    int index;
    int tokenNo;

    char query[300];

    struct Patient *patient;

    printf("\n========== BOOK OPD TOKEN ==========\n");

    // Enter patient ID
    printf("Enter Patient ID: ");
    if (scanf("%d", &patientId) != 1)
    {
        printf("Invalid Patient ID!\n");
        clearInput();
        return;
    }
    clearInput();

    // Check patient in BST
    patient = searchPatient(root, patientId);

    if (patient == NULL)
    {
        printf("\nPatient not found!\n");
        return;
    }

    printf("\nPatient Name: %s\n", patient->name);

    // Display available doctors
    printf("\nAvailable Doctors:\n");

    for (int i = 0; i < doctorCount; i++)
    {
        printf("%d - %s (%s)\n",
               doctors[i].id,
               doctors[i].name,
               doctors[i].specialization);
    }

    // Enter doctor ID
    printf("\nEnter Doctor ID: ");
    if (scanf("%d", &doctorId) != 1)
    {
        printf("Invalid Doctor ID!\n");
       clearInput();
        return;
    }
    clearInput();

    // Find doctor in array
    index = findDoctorIndex(doctors, doctorCount, doctorId);

    if (index == -1)
    {
        printf("\nDoctor not found!\n");
        return;
    }

    // Insert token into MySQL
    snprintf(query, sizeof(query),
        "INSERT INTO tokens "
        "(patient_id, doctor_id, status, visit_date) "
        "VALUES (%d, %d, 'WAITING', CURDATE())",
        patientId, doctorId);

    if (mysql_query(conn, query))
    {
        printf("\nToken booking failed: %s\n",
               mysql_error(conn));
        return;
    }

    // Get automatically generated token number
    tokenNo = (int)mysql_insert_id(conn);

    // Add token to doctor's linked queue
    enqueueToken(&doctors[index], tokenNo, patientId);

    printf("\n====================================\n");
    printf("       TOKEN BOOKED SUCCESSFULLY\n");
    printf("====================================\n");

    printf("Token Number : %d\n", tokenNo);
    printf("Patient ID   : %d\n", patientId);
    printf("Patient Name : %s\n", patient->name);
    printf("Doctor Name  : %s\n", doctors[index].name);

    printf("Status       : WAITING\n");

    printf("====================================\n");
}
