#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    int roll;
    char name[30];
    char attendance[10];
    struct Student *next;
};

struct Student *head = NULL;

void addStudent() {
    struct Student *newNode = (struct Student*) malloc(sizeof(struct Student));
    printf("\nEnter Roll No: ");
    scanf("%d", &newNode->roll);
    printf("Enter Name: ");
    scanf("%s", newNode->name);
    strcpy(newNode->attendance, "Not Marked");
    newNode->next = NULL;

    if(head == NULL)
	head = newNode;
    else {
	struct Student *temp = head;
	while(temp->next != NULL)
	    temp = temp->next;
	temp->next = newNode;
    }
    printf("\n Student Added Successfully!\n");
}

void markAttendance() {
    int r;
    char status[10];
    struct Student*temp;

    if(head == NULL) {
	printf("\nNo Students To Mark Attendance!\n");
	return;
    }

    printf("\nEnter Roll Number To Mark Attendance: ");
    scanf("%d", &r);

    temp = head;
    while(temp != NULL) {
	if(temp->roll == r) {
	    printf("Enter Status (Present/Absent): ");
	    scanf("%s", status);
	    strcpy(temp->attendance, status);
	    printf("\n Attendance Marked Successfully!\n");
	    return;
	}
	temp = temp->next;
    }
    printf("\nStudent Not Found!\n");
}

void displayAttendance() {
    struct Student *temp;

    if(head == NULL) {
	printf("\nNo Records To Display!\n");
	return;
    }

    temp = head;
    printf("\n===== Attendance List =====\n");
    printf("Roll No\tName\t\tStatus\n");
    printf("-------------------------------\n");

    while(temp != NULL) {
	printf("%d\t%s\t\t%s\n", temp->roll, temp->name, temp->attendance);
	temp = temp->next;
    }
}

void searchStudent() {
    int r;
    struct Student *temp;

    if(head == NULL) {
	printf("\nNo Data Available!\n");
	return;
    }

    printf("\nEnter Roll No to Search: ");
    scanf("%d", &r);

    temp = head;
    while(temp != NULL) {
	if(temp->roll == r) {
	    printf("\nRecord Found:");
	    printf("\nRoll: %d", temp->roll);
	    printf("\nName: %s", temp->name);
	    printf("\nAttendance: %s\n", temp->attendance);
	    return;
	}
	temp = temp->next;
    }
    printf("\nStudent Not Found!\n");
}

void deleteStudent() {
    int r;
    struct Student *temp, *prev;
    if (head == NULL){
	printf("\n No records to Delete!\n");
	return;
    }
    printf("\nEnter Roll No to Delete Record: ");
    scanf("%d", &r);

    temp = head;
    prev = NULL;

    while(temp != NULL) {
	if(temp->roll == r) {
	    if(prev == NULL)
		head = head->next;
	    else
		prev->next = temp->next;
	    free(temp);
	    printf("\n Record Deleted Successfully!\n");
	    return;
	}
	prev = temp;
	temp = temp->next;
    }
    printf("\nStudent Not Found!\n");
}


int main() {
    int choice;

    while(1) {
	printf("\n======================================");
	printf("\n  Attendance Management System in C");
	printf("\n======================================");
	printf("\n1. Add Student");
	printf("\n2. Mark Attendance");
	printf("\n3. Display All Attendance");
	printf("\n4. Search Student");
	printf("\n5. Delete Student");
	printf("\n6. Exit");
	printf("\n--------------------------------------");
	printf("\nEnter Choice: ");
	scanf("%d", &choice);

	switch(choice) {
	    case 1: addStudent(); break;
	    case 2: markAttendance(); break;
	    case 3: displayAttendance(); break;
	    case 4: searchStudent(); break;
	    case 5: deleteStudent(); break;
	    case 6: return 0;
	    default: printf("\nInvalid Choice!\n");
	}
    }
}
