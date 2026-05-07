#pragma once
#include <iostream>
#include <cstring>
using namespace std;

#include "structs.h"

enum Menu
{
    ADD_STUDENT = 1,
    SHOW_ALL_STUDENTS,
    SEARCH_BY_ID,
    SORT_BY_AVERAGE,
    SHOW_BEST_STUDENT,
    DELETE_ALL,
    EXIT
};

void showMenu()
{
    cout << "\n========== MENU ==========\n";
    cout << ADD_STUDENT << " - Add student\n";
    cout << SHOW_ALL_STUDENTS << " - Show all students\n";
    cout << SEARCH_BY_ID << " - Search student by id\n";
    cout << SORT_BY_AVERAGE << " - Sort by average\n";
    cout << SHOW_BEST_STUDENT << " - Show best student\n";
    cout << DELETE_ALL << " - Delete all students\n";
    cout << EXIT << " - Exit\n";
}

Student createStudent()
{
    Student student{};
    static uint id = 100;

    student.id = id++;

    cout << "Enter name: ";
    cin >> student.name;

    cout << "Enter average: ";
    cin >> student.average;

    cout << "Enter birthday date day month year: ";
    cin >> student.birthdayDate.day;
    cin >> student.birthdayDate.month;
    cin >> student.birthdayDate.year;

    return student;
}

void showStudent(const Student& student)
{
    cout << "\nID: " << student.id << endl;
    cout << "Name: " << student.name << endl;
    cout << "Average: " << student.average << endl;
    cout << "Birthday: "
        << student.birthdayDate.day << "."
        << student.birthdayDate.month << "."
        << student.birthdayDate.year << endl;
}

void addStudent(Student*& students, uint& size)
{
    Student* newStudents = new Student[size + 1];

    for (uint i = 0; i < size; i++)
    {
        newStudents[i] = students[i];
    }

    newStudents[size] = createStudent();

    delete[] students;
    students = newStudents;
    size++;
}

void showAllStudents(const Student* students, uint size)
{
    if (size == 0)
    {
        cout << "List is empty\n";
        return;
    }

    for (uint i = 0; i < size; i++)
    {
        showStudent(students[i]);
    }
}

void searchStudentById(const Student* students, uint size)
{
    uint id;
    cout << "Enter id: ";
    cin >> id;

    for (uint i = 0; i < size; i++)
    {
        if (students[i].id == id)
        {
            showStudent(students[i]);
            return;
        }
    }

    cout << "Student not found\n";
}

void sortByAverage(Student* students, uint size)
{
    for (uint i = 0; i < size; i++)
    {
        for (uint j = 0; j < size - 1; j++)
        {
            if (students[j].average > students[j + 1].average)
            {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    cout << "Students sorted by average\n";
}

void showBestStudent(const Student* students, uint size)
{
    if (size == 0)
    {
        cout << "List is empty\n";
        return;
    }

    uint bestIndex = 0;

    for (uint i = 1; i < size; i++)
    {
        if (students[i].average > students[bestIndex].average)
        {
            bestIndex = i;
        }
    }

    cout << "\nBest student:\n";
    showStudent(students[bestIndex]);
}

void deleteAllStudents(Student*& students, uint& size)
{
    delete[] students;
    students = nullptr;
    size = 0;

    cout << "All students deleted\n";
}

void runAcademy()
{
    Student* students = nullptr;
    uint size = 0;
    uint choice;

    do
    {
        showMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case ADD_STUDENT:
            addStudent(students, size);
            break;

        case SHOW_ALL_STUDENTS:
            showAllStudents(students, size);
            break;

        case SEARCH_BY_ID:
            searchStudentById(students, size);
            break;

        case SORT_BY_AVERAGE:
            sortByAverage(students, size);
            break;

        case SHOW_BEST_STUDENT:
            showBestStudent(students, size);
            break;

        case DELETE_ALL:
            deleteAllStudents(students, size);
            break;

        case EXIT:
            deleteAllStudents(students, size);
            cout << "Program finished\n";
            break;

        default:
            cout << "Wrong choice\n";
        }

    } while (choice != EXIT);
}