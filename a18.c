/* 
Author: Ruben Chavez
Date: 11/13/24
This program gives access to a user to view and edit 
student records in the student.data file. It shows all the
records and allows for any fields of the records to be modified.
However, only the fields of the records that the user spefcies 
they want to change. 
*/

#include <stdio.h>
#include <stdlib.h>
#include "student.h"
#include "getdouble.h"

// Function prototypes
// Displays all valid records in the file
void displayRecords(FILE *filePointer); 
// Edits a specific record in the file
void editRecord(FILE *filePointer);    

int main() {
    // Open the binary file
    FILE *filePointer = fopen("students.data", "rb+");
    // Check if file opening failed
    if (filePointer == NULL) { 
        printf("Error: Could not open file.\n");
        // Exit with an error code
        return 1; 
    }

    // User's choice to continue editing
    char choice = 'y'; 
    // Looo while the user wants to edit records   
    while (choice == 'y' || choice == 'Y') { 
        // Show all current records in the file
        displayRecords(filePointer); 
        // Allow the user to edit a specific record
        editRecord(filePointer);    

        printf("Keep editing records? Yes(y) or No(n): ");
        // Get the user's decision
        scanf(" %c", &choice);       
        // Clear input buffer
        while (getchar() != '\n'); 
    }

    // Close the file after all operations
    fclose(filePointer); 
    printf("The file \"students.data\" was successfully updated.\n");
    // Exit the program 
    return 0; 
}

// Displays all valid records in the file
void displayRecords(FILE *filePointer) {
    // Declare a variable to hold a single record
    Student student;          
    // Move the file pointer to the start of the file
    rewind(filePointer);      
    printf("\nNumber  FirstName  LastName  Age  GPA\n");
    printf("------  ---------  --------  ---  ---\n");

    // Read each record sequentially until the end of the file
    while (fread(&student, sizeof(Student), 1, filePointer)) {
        // Check if the record is valid 
        if (student.number != -1) { 
            // Print record details 
            printf("%6d  %9s  %9s  %3d  %.1f\n", 
                   student.number, student.first, student.last,
                   student.age, student.gpa);
        }
    }
    printf("\n");
}

// Allows the user to edit a specific record
void editRecord(FILE *filePointer) {
    // Holds the record number to edit
    int recordNumber; 
    // Temp variable to store the record being edited
    Student student;  

    printf("Enter the record number you wish to edit: ");
    // Get the record number from the user
    scanf("%d", &recordNumber); 

    // Move the file pointer to the specified record
    if (fseek(filePointer, recordNumber * sizeof(Student), SEEK_SET) != 0) {
        printf("Error: Record #%d does not exist.\n", recordNumber);
        // Exit the function if the record does not exist
        return; 
    }

    // Read the record at the specified position
    if (fread(&student, sizeof(Student), 1, filePointer) != 1) {
        printf("Error: Could not read record #%d.\n", recordNumber);
        // Exit the function if reading failed
        return; 
    }

    // Check if the record is valid 
    if (student.number == -1) {
        // Inform the user that the record cannot be edited
        printf("Error: Record #%d does not exist!. Edit canceled.\n", recordNumber);
        // Exit the function if the record is blank
        return;
    }

    // Display the selected record's details
    printf("You selected record #%d:\n", recordNumber);
    printf("%6d  %9s  %9s  %3d  %.1f\n",
           student.number, student.first, student.last,
           student.age, student.gpa);

    // Variable to store the field the user wants to edit
    char field; 
    printf("Do you wish to edit first name (f), last name (l), age (a), or GPA (g)? ");
    // Get the field choice from the user
    scanf(" %c", &field); 
    // Clear input bufffer
    while (getchar() != '\n'); 

    // Edit the chosen field based on the user's input
    switch (field) {
        case 'f': 
            // Edit first name
            printf("Enter new first name: ");
            scanf("%s", student.first);
            break;
        case 'l': 
            // Edit last name
            printf("Enter new last name: ");
            scanf("%s", student.last);
            break;
        case 'a': 
            // Edit age
            printf("Enter new age: ");
            scanf("%d", &student.age);
            break;
        case 'g': 
            // Edit GPA
            printf("Enter new GPA: ");
            student.gpa = getdouble(); 
            // Ensure GPA is 0.0 if invalid input is given
            printf("New GPA entered is %.2f\n", student.gpa); 
            break;

        default: 
            // Handle invalid field selection
            printf("Error: Invalid field selection.\n");
            // Exit
            return; 
    }

    // Move the file pointer back to the correct record position
    if (fseek(filePointer, recordNumber * sizeof(Student), SEEK_SET) != 0) {
        printf("Error: Could not seek to record #%d.\n", recordNumber);
        // Exit
        return; 
    }

    // Write the updated record back to the file
    if (fwrite(&student, sizeof(Student), 1, filePointer) != 1) {
        printf("Error: Could not write updated record #%d.\n", recordNumber);
        // Exit
        return; 
    }

    printf("Record #%d successfully updated.\n", recordNumber); 
}
