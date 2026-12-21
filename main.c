#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

#include "structures.h"
#include "booking2.c"
#include "BST.c"
#include "history.c"
#include "doctor3.c"
#include "patirnt.c"
#include "token.c"
#include "report.c"
#include "queue.c"

MYSQL *conn;   

void connectDB() {
    conn = mysql_init(NULL);

    if (conn == NULL) {
        printf("MySQL initialization failed\n");
        exit(1);
    }

    if (mysql_real_connect(conn, "127.0.0.1", "root", "vaibhav","opd_db", 3306, NULL, 0) == NULL) {
        printf("Database connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        exit(1);
    }

    printf("Connected to Hospital OPD database\n");
}

void clearInput() {
    int c = getchar();
    while (c != '\n' && c != EOF)
        c = getchar();
}

void readLine(char str[], int size) {
    int i = 0;
    if (fgets(str, size, stdin) == NULL) {
        str[0] = '\0';
        return;
    }
    while (str[i] != '\0' && str[i] != '\n')
        i++;
    if (str[i] == '\n')
        str[i] = '\0';
    else
        clearInput();
}


void freeDoctorQueues(struct Doctor doctors[], int doctorCount)
{
    int i;
    struct Token *temp;

    for (i = 0; i < doctorCount; i++)
    {
        while (doctors[i].front != NULL)
        {
            temp = doctors[i].front;
            doctors[i].front = doctors[i].front->next;
            free(temp);
        }

        doctors[i].rear = NULL;
    }
}



int main()
{
    connectDB();

    struct Patient *root = NULL;
    struct Doctor doctors[MAX_DOCTORS];

    int doctorCount = 0;
    int choice;
    int patientId;
    int doctorId;
    int tokenNo;
    int index;

    char notes[200];

    printf("\n====================================\n");
    printf("     HOSPITAL OPD TOKEN SYSTEM\n");
    printf("====================================\n");

    printf("\nDatabase connected successfully!\n");

    
    printf("\nLoading project data...\n");

    loadPatients(&root);

    loadDoctors(doctors, &doctorCount);

    loadWaitingTokens(doctors, doctorCount);

    printf("\nAll data loaded successfully!\n");


    /* Main menu */

    do
    {
        printf("\n\n====================================\n");
        printf("       HOSPITAL OPD TOKEN SYSTEM\n");
        printf("====================================\n");

        printf("1. Register New Patient\n");
        printf("2. Search Patient and View History\n");
        printf("3. Book OPD Token\n");
        printf("4. Call Next Patient\n");
        printf("5. Cancel Token\n");
        printf("6. Display All Doctors' Queues\n");
        printf("7. Display All Doctors\n");
        printf("8. Daily Doctor Report\n");
        printf("9. Exit\n");

        printf("====================================\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Enter a number.\n");
            clearInput();
            continue;
        }

        clearInput();


        switch (choice)
        {
            
            case 1:

                registerPatient(&root);

                break;

            case 2:

                printf("\nEnter Patient ID: ");

                if (scanf("%d", &patientId) != 1)
                {
                    printf("Invalid Patient ID!\n");
                    clearInput();
                    break;
                }

                clearInput();

                struct Patient *patient;

                patient = searchPatient(root, patientId);

                if (patient == NULL)
                {
                    printf("\nPatient not found!\n");
                }
                else
                {
                    displayPatient(patient);

                    struct Visit *history;

                    history = loadHistory(patientId);

                    displayHistory(history);

                    freeHistory(history);
                }

                break;


            case 3:

                bookToken(root, doctors, doctorCount);

                clearInput();

                break;



            case 4:

                displayDoctors(doctors, doctorCount);

                printf("\nEnter Doctor ID: ");

                if (scanf("%d", &doctorId) != 1)
                {
                    printf("Invalid Doctor ID!\n");
                    clearInput();
                    break;
                }

                clearInput();

                index = findDoctorIndex( doctors,doctorCount,doctorId);

                if (index == -1)
                {
                    printf("Doctor not found!\n");
                    break;
                }

                if (doctors[index].front == NULL)
                {
                    printf("No patients waiting for this doctor.\n");
                    break;
                }

                printf("\nEnter doctor's note: ");

                fgets(notes, sizeof(notes), stdin);

                notes[strcspn(notes, "\n")] = '\0';

                callNextPatient(&doctors[index],notes);

                break;


            case 5:

                displayDoctors(doctors, doctorCount);

                printf("\nEnter Doctor ID: ");

                if (scanf("%d", &doctorId) != 1)
                {
                    printf("Invalid Doctor ID!\n");
                    clearInput();
                    break;
                }

                printf("Enter Token Number: ");

                if (scanf("%d", &tokenNo) != 1)
                {
                    printf("Invalid Token Number!\n");
                    clearInput();
                    break;
                }

                clearInput();

                index = findDoctorIndex(doctors,doctorCount,doctorId);

                if (index == -1)
                {
                    printf("Doctor not found!\n");
                    break;
                }

                cancelToken(&doctors[index],tokenNo);

                break;


            case 6:

                displayAllQueues(doctors,doctorCount);

                break;



            case 7:

                displayDoctors(doctors, doctorCount);

                break;


            case 8:

                generateReport(doctors,doctorCount);

                break;


            case 9:

                printf("\nExiting Hospital OPD Token System...\n");

                break;


            default:

                printf("\nInvalid choice! Please try again.\n");
        }

    } while (choice != 9);



    freePatientTree(root);

    freeDoctorQueues(doctors, doctorCount);



    mysql_close(conn);

    printf("\nDatabase connection closed.\n");
    printf("Thank you for using the system!\n");

    return 0;
}