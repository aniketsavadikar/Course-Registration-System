#include <stdio.h>
#include <string.h>

#define MAX_COURSES 50
#define MAX_STUDENTS 50

// ----------- Structures -------------
typedef struct {
    int courseID;
    char courseName[50];
    char facultyName[50];
} Course;

typedef struct {
    int studentID;
    char studentName[50];
    int registeredCourses[10];
    int courseCount;
} Student;

// ----------- Global Arrays -------------
Course courses[MAX_COURSES];
Student students[MAX_STUDENTS];

int courseCount = 0;
int studentCount = 0;

// ----------- Function Prototypes -------------
void addCourse();
void viewCourses();
void addStudent();
void registerCourse();
void viewStudentSchedule();

// ----------- Add Course (Admin/Faculty) -------------
void addCourse() {
    printf("\n--- Add New Course ---\n");
    printf("Enter Course ID: ");
    scanf("%d", &courses[courseCount].courseID);
    getchar();

    printf("Enter Course Name: ");
    fgets(courses[courseCount].courseName, 50, stdin);
    courses[courseCount].courseName[strcspn(courses[courseCount].courseName, "\n")] = '\0';

    printf("Enter Faculty Name: ");
    fgets(courses[courseCount].facultyName, 50, stdin);
    courses[courseCount].facultyName[strcspn(courses[courseCount].facultyName, "\n")] = '\0';

    courseCount++;
    printf("Course Added Successfully!\n");
}

// ----------- View All Courses -------------
void viewCourses() {
    printf("\n--- Available Courses ---\n");
    for (int i = 0; i < courseCount; i++) {
        printf("%d. [%d] %s | Faculty: %s\n", 
               i + 1, courses[i].courseID, courses[i].courseName, courses[i].facultyName);
    }
}

// ----------- Add Student -------------
void addStudent() {
    printf("\n--- Add New Student ---\n");
    printf("Enter Student ID: ");
    scanf("%d", &students[studentCount].studentID);
    getchar();

    printf("Enter Student Name: ");
    fgets(students[studentCount].studentName, 50, stdin);
    students[studentCount].studentName[strcspn(students[studentCount].studentName, "\n")] = '\0';

    students[studentCount].courseCount = 0;

    studentCount++;
    printf("Student Added Successfully!\n");
}

// ----------- Register Course for a Student -------------
void registerCourse() {
    int sid, cid;
    printf("\nEnter Student ID: ");
    scanf("%d", &sid);

    int sIndex = -1;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == sid)
            sIndex = i;
    }

    if (sIndex == -1) {
        printf("Student Not Found!\n");
        return;
    }

    viewCourses();
    printf("Enter Course ID to Register: ");
    scanf("%d", &cid);

    int cIndex = -1;
    for (int i = 0; i < courseCount; i++) {
        if (courses[i].courseID == cid)
            cIndex = i;
    }

    if (cIndex == -1) {
        printf("Course Not Found!\n");
        return;
    }

    students[sIndex].registeredCourses[students[sIndex].courseCount] = cid;
    students[sIndex].courseCount++;

    printf("Course Registered Successfully!\n");
}

// ----------- View Student Schedule -------------
void viewStudentSchedule() {
    int sid;
    printf("\nEnter Student ID: ");
    scanf("%d", &sid);

    int sIndex = -1;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].studentID == sid)
            sIndex = i;
    }

    if (sIndex == -1) {
        printf("Student Not Found!\n");
        return;
    }

    printf("\n--- %s's Schedule ---\n", students[sIndex].studentName);

    for (int i = 0; i < students[sIndex].courseCount; i++) {
        int cid = students[sIndex].registeredCourses[i];
        for (int j = 0; j < courseCount; j++) {
            if (courses[j].courseID == cid)
                printf("%d. %s (Faculty: %s)\n", i + 1, courses[j].courseName, courses[j].facultyName);
        }
    }
}

// ----------- Main Program -------------
int main() {
    int choice;

    while (1) {
        printf("\n=============================\n");
        printf("   COURSE REGISTRATION MENU  \n");
        printf("=============================\n");
        printf("1. Add Course (Admin)\n");
        printf("2. View Courses\n");
        printf("3. Add Student\n");
        printf("4. Register Student for Course\n");
        printf("5. View Student Schedule\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: addCourse(); break;
            case 2: viewCourses(); break;
            case 3: addStudent(); break;
            case 4: registerCourse(); break;
            case 5: viewStudentSchedule(); break;
            case 6: 
                printf("Exiting Program...\n");
                return 0;
            default:
                printf("Invalid Choice! Try Again.\n");
        }
    }

         return 0;
}