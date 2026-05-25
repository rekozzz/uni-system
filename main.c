#include<stdio.h>
#include<string.h>
#define p printf
#define s scanf
char User_Type,ColorMode,returnValue;
char Student_Type,Staff_type,advisor_type;
int flag=1;
int arr[7];
int num_courses;
struct course {
    int id;
    char name[50];
    int creditHours;
    char prerequisite[3];
};

struct student {
    int id;
    char name[50];
    int age;
    int division;
    char divisionType;
    float highSchoolGrade;
    float espgrade;
    char espStatus;
    struct course courses[7];
    int creditHours;
    float gpa;
    int password;
    char semester;
};

struct instructor {
    int id;
    char name[50];
    int password;
};

struct Grade {
    int studentId;
    int courseId;
    float score;
    char CourseGrade;
    char courseStatus[2];
    int numcourses;
    int maxcourses;
};

void GoBackOrExit()
{
    char Option;
    printf("[1] Go back \n[0] Exit : ");
    scanf("%c",&Option);
    if(Option == '0')
    {
        ExitProject();
    }
    else
    {
        system("cls");
    }
}

void saveStudents(struct student students[], int count) {
    FILE* file = fopen("students.txt", "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    students[count].semester= '0';
    fprintf(file, "%d,%s,%d,%c,%c,%d,%c\n", students[count].id, students[count].name,students[count].age,students[count].divisionType,students[count].espStatus,students[count].password,students[count].semester);
    fclose(file);
    }

int loadStudents(struct student students[]) {
    FILE* file = fopen("students.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%d,%[^,],%*d,%*c,%*c,%*d,%*c\n", &students[count].id, students[count].name) != EOF) {
        count++;
    }

    fclose(file);
    return count;
    }

void saveInstructors(struct instructor instructors[], int count) {
    FILE* file = fopen("instructors.txt", "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    fprintf(file, "%d,%s,%d\n",instructors[count].id,instructors[count].name,instructors[count].password);
    fclose(file);
    }

int loadinstructors(struct instructor instructors[]) {
    FILE* file = fopen("instructors.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%d,%[^\n]\n", &instructors[count].id, instructors[count].name) != EOF) {
        count++;
    }

    fclose(file);
    return count;
    }

void saveGrades(struct Grade grades[], int count) {
    FILE* file = fopen("grades.txt", "w");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%d,%.2f,%s\n", grades[i].studentId, grades[i].courseId, grades[i].score,grades[i].courseStatus);
    }

    fclose(file);
    }

int loadGrades(struct Grade grades[]) {
    FILE* file = fopen("grades.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%d,%d,%f,%[^\n]\n", &grades[count].studentId, &grades[count].courseId, &grades[count].score,&grades[count].courseStatus) != EOF) {
        count++;
    }

    fclose(file);
    return count;
    }

void saveCourses(struct course courses[], int count) {
    FILE* file = fopen("courses.txt", "w");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%s,%d\n", courses[i].id, courses[i].name,courses[i].prerequisite,courses[i].creditHours);
    }

    fclose(file);
    }

int loadCourses(struct course courses[]) {
    FILE* file = fopen("courses.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }

    int count = 0;
    while (fscanf(file, "%d,%[^,],%[^,],%d\n", &courses[count].id, &courses[count].name,&courses[count].prerequisite,&courses[count].creditHours) != EOF) {
        count++;
    }

    fclose(file);
    return count;
    }

void saveInstructorCorces(int instructorId,int CousreId,char courseName[50])
{
     FILE* file = fopen("instructorCourses.txt", "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }
        fprintf(file, "%d,%d,%s\n",instructorId,CousreId,courseName);

    fclose(file);
}

int notExistedStudent(int id,int password)
{
    FILE* file = fopen("students.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }
    int fileID, filePassword;
    int notFound =1;
    while (fscanf(file, "%d,%*[^,],%*d,%*c,%*c,%d,%*c\n", &fileID, &filePassword) == 2) {
        if (fileID == id && filePassword == password) {
            notFound = 0;
            break;
        }
    }
    fclose(file);
    return notFound;
}

int notExistedID(int id,struct student students[],int studentCount)
{
    FILE* file = fopen("students.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }
    int fileID;
    int notFound = 1;
    while (fscanf(file, "%d,%*[^,],%*d,%*c,%*c,%*d,%*c\n", &fileID) == 1) {
        if (fileID == id) {
            notFound = 0;
            fscanf(file,"%d,%s,%d,%c,%c,%d,%c\n",&students[studentCount].id,&students[studentCount].name,&students[studentCount].age,&students[studentCount].divisionType,&students[studentCount].espStatus,&students[studentCount].password,&students[studentCount].semester);
            break;
        }
    }
    fclose(file);
    return notFound;
}

int notExistedInstructor(int id,int password)
{
    FILE* file = fopen("instructors.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }
    int fileID, filePassword;
    int notFound =1;
    while (fscanf(file, "%d,%*[^,],%d", &fileID, &filePassword) == 2) {
        if (fileID == id && filePassword == password) {
            notFound = 0;

            break;
        }
    }
    fclose(file);
    return notFound;
}

int notExistedInstructorID(int id)
{
    FILE* file = fopen("instructors.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }
    int fileID;
    int notFound = 1;
    while (fscanf(file, "%d,%*[^,],%*d\n", &fileID) == 1) {
        if (fileID == id) {
            notFound = 0;
            break;
        }
    }
    fclose(file);
    return notFound;
}

int alreadyExistedcourse(int id,int courseID)
{
    FILE* file = fopen("grades.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }
    int ID, courseid;
    char status[2];
    int Found =0;
    while (fscanf(file, "%d,%d,%*f,%[^\n]\n", &ID, &courseid,status) == 3) {
        if (ID == id && courseID == courseid) {

                if(status[0]!='w')
                {Found = 1;
                break;}
        }
    }
    fclose(file);
    return Found;
}
char name[50];
void coursename(int courseid)
{
    FILE* file = fopen("courses.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return ;
    }
    int ID;

    while (fscanf(file, "%d,%[^,],%*[^,],%*d\n", &ID, &name) != EOF) {
        if(courseid==ID)
        {
            break;
        }
    }

    fclose(file);
}
char grade[2];
float points=0.0;
void studentcourse(int id)
{
    FILE* file = fopen("grades.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return ;
    }
    int ID, courseid;
    char status[2];
    float coursescore;
    printf("+------------------------------------------+-----------------+------------------+\n");
    printf("|                Course Name               |  credit Hours   |      grade       |\n");
    printf("+------------------------------------------+-----------------+------------------+\n");
    while (fscanf(file, "%d,%d,%f,%[^\n]\n", &ID, &courseid,&coursescore,status) == 4) {
        if (ID == id ) {
            coursename(courseid);
            if(status[0]=='r'||status[0]=='w')
            printf("| %-40s | %-15d | %-16f |\n",name,courseCreditHours(courseid),coursescore);
            else{
                grade[0]=status[0];
                grade[1]=status[1];
                gradetoPoints();
                printf("| %-40s | %-15d | %-16f |\n",name,courseCreditHours(courseid),coursescore);
            }


        }
    }
printf("+------------------------------------------+-----------------+------------------+\n");

    fclose(file);
}

int alreadyRegisterdcourse(int id,int courseID)
{
    FILE* file = fopen("instructorCourses.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }
    int ID, courseid;
    int Found =0;
    while (fscanf(file, "%d,%d,%*[^\n]\n", &ID, &courseid) !=EOF) {
        if (ID == id && courseID == courseid) {
            Found = 1;
            break;
        }
    }
    fclose(file);
    return Found;
}

void printInstructorCourses(int id)
{
    FILE* file = fopen("instructorCourses.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return ;
    }
    int ID, courseid;
    char courseName[50];
    while (fscanf(file, "%d,%d,%[^\n]\n", &ID, &courseid,&courseName) == 3) {
        if (ID == id ) {
            p("%d. %s\n",courseid,courseName);
        }
    }
    fclose(file);
}

void printRegisteredtoCourse(int courseID)
{
     FILE* file = fopen("students.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return ;
    }
    int fileID;
    char name[50];
    while (fscanf(file, "%d,%[^,],%*d,%*c,%*c,%*d,%*[^\n]\n", &fileID,&name) == 2) {
        if(alreadyExistedcourse(fileID,courseID))
        {
            p("%d. %s\n",fileID,name);
        }
    }
    fclose(file);
}
int coursecount;
void registeredcourses(int id)
{
    FILE* file = fopen("grades.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return ;
    }
    int ID;
    char status[2];
    int count =0,courseid;
    while (fscanf(file, "%d,%d,%*f,%[^\n]\n", &ID,&courseid,status) == 3) {
        if (ID == id) {
            if(status[0]=='r'||!alreadyExistedcourse(ID,courseid))
            {
                count++;
            }else  continue;
        }
    }
    coursecount=count;
    fclose(file);
}
char *gradesptr;
void registeredcoursesgrades(int id)
{
    FILE* file = fopen("grades.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return ;
    }
    int ID;
    static char states[7][2];
    char status[2];
    int count =0,courseid;
    while (fscanf(file, "%d,%d,%*f,%[^\n]\n", &ID,&courseid,status) == 3) {
        if (ID == id) {
            if(status[0]!='r'||status[0]!='w')
            {
                states[count][0]=status[0];
                states[count][1]=status[1];
                count++;
            }else  continue;
        }
    }
    gradesptr=states;
    coursecount=count;
    fclose(file);
}

int registeration_status(struct student students[],int studentCount)
{
    int accepted = 1;
    if((students[studentCount].highSchoolGrade<64.0)||(students[studentCount].division==3))
    {
        accepted=0;
    }
    if(students[studentCount].espgrade>=20)
    {
        students[studentCount].espStatus='P';
    }else students[studentCount].espStatus='F';
    if(students[studentCount].division==1)
    students[studentCount].divisionType='S';
    else if(students[studentCount].division==2)
    students[studentCount].divisionType='M';
    return accepted;
}

void statustoGrade(struct Grade grades[], int gradeIndex)
{
    if(grades[gradeIndex].score>=96.0)
    {
        grades[gradeIndex].courseStatus[0]='A';
        grades[gradeIndex].courseStatus[1]='+';
    }else if(grades[gradeIndex].score<96.0&&grades[gradeIndex].score>=92.0)
    {
        grades[gradeIndex].courseStatus[0]='A';
        grades[gradeIndex].courseStatus[1]='\0';
    }else if(grades[gradeIndex].score<92.0&&grades[gradeIndex].score>=88.0)
    {
        grades[gradeIndex].courseStatus[0]='A';
        grades[gradeIndex].courseStatus[1]='-';
    }else if(grades[gradeIndex].score<88.0&&grades[gradeIndex].score>=84.0)
    {
        grades[gradeIndex].courseStatus[0]='B';
        grades[gradeIndex].courseStatus[1]='+';
    }else if(grades[gradeIndex].score<84.0&&grades[gradeIndex].score>=80.0)
    {
        grades[gradeIndex].courseStatus[0]='B';
        grades[gradeIndex].courseStatus[1]='\0';
    }else if(grades[gradeIndex].score<80.0&&grades[gradeIndex].score>=76.0)
    {
        grades[gradeIndex].courseStatus[0]='B';
        grades[gradeIndex].courseStatus[1]='-';
    }else if(grades[gradeIndex].score<76.0&&grades[gradeIndex].score>=72.0)
    {
        grades[gradeIndex].courseStatus[0]='C';
        grades[gradeIndex].courseStatus[1]='+';
    }else if(grades[gradeIndex].score<72.0&&grades[gradeIndex].score>=68.0)
    {
        grades[gradeIndex].courseStatus[0]='C';
        grades[gradeIndex].courseStatus[1]='\0';
    }else if(grades[gradeIndex].score<68.0&&grades[gradeIndex].score>=64.0)
    {
        grades[gradeIndex].courseStatus[0]='C';
        grades[gradeIndex].courseStatus[1]='-';
    }else if(grades[gradeIndex].score<64.0&&grades[gradeIndex].score>=60.0)
    {
        grades[gradeIndex].courseStatus[0]='D';
        grades[gradeIndex].courseStatus[1]='+';
    }else if(grades[gradeIndex].score<60.0&&grades[gradeIndex].score>=55.0)
    {
        grades[gradeIndex].courseStatus[0]='D';
        grades[gradeIndex].courseStatus[1]='\0';
    }else if(grades[gradeIndex].score<55.0&&grades[gradeIndex].score>=50.0)
    {
        grades[gradeIndex].courseStatus[0]='D';
        grades[gradeIndex].courseStatus[1]='-';
    }else if(grades[gradeIndex].score<50.0)
    {
        grades[gradeIndex].courseStatus[0]='F';
        grades[gradeIndex].courseStatus[1]='\0';
    }
}

float gradestoPoints(struct Grade grades[], int courseid,int studentid, int gradeCount)
{
    int gradeIndex = -1;
        for (int i = 0; i < gradeCount; i++) {
            if (grades[i].studentId == studentid && grades[i].courseId == courseid) {
                gradeIndex = i;
                break;
            }
        }

    if((grades[gradeIndex].courseStatus[0]=='A')&&(grades[gradeIndex].courseStatus[1]=='+'))
    {
        return 4.0;
    }else if((grades[gradeIndex].courseStatus[0]='A')&&(grades[gradeIndex].courseStatus[1]=='-'))
    {
        return 3.4;
    }else if((grades[gradeIndex].courseStatus[0]='A'))
    {
        return 3.7;
    }if((grades[gradeIndex].courseStatus[0]=='B')&&(grades[gradeIndex].courseStatus[1]=='+'))
    {
        return 3.2;
    }else if((grades[gradeIndex].courseStatus[0]='B')&&(grades[gradeIndex].courseStatus[1]=='-'))
    {
        return 2.8;
    }else if((grades[gradeIndex].courseStatus[0]='B'))
    {
        return 3.0;
    }if((grades[gradeIndex].courseStatus[0]=='C')&&(grades[gradeIndex].courseStatus[1]=='+'))
    {
        return 2.6;
    }else if((grades[gradeIndex].courseStatus[0]='C')&&(grades[gradeIndex].courseStatus[1]=='-'))
    {
        return 2.2;
    }else if((grades[gradeIndex].courseStatus[0]='C'))
    {
        return 2.4;
    }if((grades[gradeIndex].courseStatus[0]=='D')&&(grades[gradeIndex].courseStatus[1]=='+'))
    {
        return 2.0;
    }else if((grades[gradeIndex].courseStatus[0]='D')&&(grades[gradeIndex].courseStatus[1]=='-'))
    {
        return 1.0;
    }else if((grades[gradeIndex].courseStatus[0]='D'))
    {
        return 1.5;
    }else if((grades[gradeIndex].courseStatus[0]='F'))
    {
        return 0.0;
    }
}

void gradetoPoints()
{
    points=0.0;
    if((grade[0]=='A')&&(grade[1]=='+'))
    {
        points=4.0;
    }else if((grade[0]='A')&&(grade[1]=='-'))
    {
        points=3.4;
    }else if((grade[0]='A'))
    {
        points=3.7;
    }if((grade[0]=='B')&&(grade[1]=='+'))
    {
        points= 3.2;
    }else if((grade[0]='B')&&(grade[1]=='-'))
    {
        points= 2.8;
    }else if((grade[0]='B'))
    {
        points= 3.0;
    }if((grade[0]=='C')&&(grade[1]=='+'))
    {
        points=2.6;
    }else if((grade[0]='C')&&(grade[1]=='-'))
    {
        points=2.2;
    }else if((grade[0]='C'))
    {
        points= 2.4;
    }if((grade[0]=='D')&&(grade[1]=='+'))
    {
        points= 2.0;
    }else if((grade[0]='D')&&(grade[1]=='-'))
    {
        points= 1.0;
    }else if((grade[0]='D'))
    {
        points= 1.5;
    }else if((grade[0]='F'))
    {
        points= 0.0;
    }
}

void saveGPA(int studentid,float studentGPA)
{
    FILE* file = fopen("studentsGPA.txt", "a");
    if (file == NULL) {
        printf("Error opening file.\n");
        return ;
    }
    fprintf(file,"%d,%0.2f\n",studentid,studentGPA);
}

int courseCreditHours(int courseID)
{
    FILE* file = fopen("courses.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 0;
    }
    int fID,creditHours;
    while(fscanf(file,"%d,%*[^,],%*d,%d",&fID,&creditHours)==2)
    {
        if(fID==courseID)
        break;
        else continue;
    }
    return creditHours;
}


void ExitProject()
{
    system("cls");
    int i;
    char bye[100]    = "--------|Thanks For Using|--------\n";
    char bye2[100]   = "--------- |AAST Portal| ----------\n";
    for(i=0; i<strlen(bye); i++)
    {
        printf("%c",bye[i]);
        Sleep(40);
    }
    for(i=0; i<strlen(bye2); i++)
    {
        printf("%c",bye2[i]);
        Sleep(40);
    }
    exit(0);
}


float calculate_gpa(char grades[], int credits[], int num_courses) {
    float grade_points[] = {4.0, 3.7, 3.4, 3.2, 3.0, 2.8, 2.6, 2.4, 2.2, 2.0, 1.5, 1.0, 0.0};

    int total_credits = 0;
    float total_grade_points = 0.0;

    for (int i = 0; i < num_courses; i++) {
        switch (grades[i]) {
            case 'A+':
            total_grade_points += grade_points[0] * credits[i];
            case 'A':
                total_grade_points += grade_points[1] * credits[i];
                break;
            case 'A-':
                total_grade_points += grade_points[2] * credits[i];
                break;
            case 'B+':
                total_grade_points += grade_points[3] * credits[i];
                break;
            case 'B':
                total_grade_points += grade_points[4] * credits[i];
                break;
            case 'B-':
                total_grade_points += grade_points[5] * credits[i];
                break;
            case 'C+':
                total_grade_points += grade_points[6] * credits[i];
                break;
            case 'C':
                total_grade_points += grade_points[7] * credits[i];
                break;
            case 'C-':
                total_grade_points += grade_points[8] * credits[i];
                break;
            case 'D+':
                total_grade_points += grade_points[9] * credits[i];
                break;
            case 'D':
                total_grade_points += grade_points[10] * credits[i];
                break;
            case 'D-':
                total_grade_points += grade_points[11] * credits[i];
                break;
            case 'F':
                total_grade_points += grade_points[12] * credits[i];
                break;
        }

        total_credits += credits[i];
    }

    if (total_credits == 0) {
        return 0.0;
    }

    float gpa = total_grade_points / total_credits;
    return gpa;
}

void NewStudents(struct student students[],int studentCount){
    system("cls");
    p("Welcome to AASTMT !\n");
    p("This is a register form to apply to the collage.\n");
    p("please fill the following information :\n");
    p("Enter your (first last) name : ");
    s(" ");
    fgets(students[studentCount].name,sizeof(students->name),stdin);
    students[studentCount].name[strcspn(students[studentCount].name, "\n")] = '\0';
    p("ENter your age : ");
    s(" %d",&students[studentCount].age);

    flag=1;
    do
    {
        if(flag)
        {
            p("Enter your high school grade : ");
            flag=0;
        }else {
            p("Ivalid grade please try again : ");
        }

        s(" %f",&students[studentCount].highSchoolGrade);

    } while (students[studentCount].highSchoolGrade>100||students[studentCount].highSchoolGrade<0);

    p("Enter your division : \n");
    p("For Scientific section choose : 1 \n");
    p("For Mathimatical section choose : 2 \n");
    p("For Literary section choose : 3 \n");
    p("Enter your choice : ");
    flag=1;
    do{
        if(flag)
        {
            s(" %d",&students[studentCount].division);
            flag=0;
        }

        else {
            p("Invalide input please try again : ");
            flag=1;
        }
    }while(!(students[studentCount].division==1||students[studentCount].division==2||students[studentCount].division==3));
    p("Enter your grade in esp exam : ");
    flag=1;
    do
    {
        if(flag)
        {
            s("%f",&students[studentCount].espgrade);
            flag=0;
        }else
        {
            p("Invalid grade please try again : ");
            flag=1;
        }
    } while (students[studentCount].espgrade>50||students[studentCount].espgrade<0);


    if(registeration_status(students,studentCount))
    {
        flag=1;
        int notEqual=0;
        int cpass;
        do{
            if(flag)
            {
                p("Create a password (numbers only): ");
                flag=0;
            }else{
                p("Error : password doesn't match please try again : ");
            }
            s(" %d",&students[studentCount].password);
            p("please confirm your password : ");
            s(" %d",&cpass);
            if(cpass==students[studentCount].password)
            {
                notEqual=0;
            }else {
                notEqual=1;
            }

        }while(notEqual);
        students[studentCount].id=studentCount;
        p("Registeration successfully Your ID : %d.\n",students[studentCount].id);
        saveStudents(students, studentCount++);
    }else {
        p("Sorry We can't accept you ): ");
        return;
    }
    /*
        students[studentCount].id=studentCount;
        p("Student registered successfully Your ID : %d.\n",students[studentCount].id);
        //p("%s",students[studentCount].name);
        //studentCount++;
        saveStudents(students, studentCount++);
        break;
    */
    p("[1]return back to home screen.\n");
    p("[2]End program.\n");
    p("Enter your choice : ");
    flag=1;
    do
    {
        if(flag)
        {
            s(" %c",&returnValue);
            flag=0;
        }else {
            p("invalid input please try again : ");
            flag=1;
        }
    } while (!(returnValue=='1'||returnValue=='2'));
    switch (returnValue)
    {
    case '1':
         system("cls");
        return;
        break;
    case '2':
        ExitProject();
        break;
    }

    }

void registeredstudents(struct student students[],int studentCount,struct Grade grades[],int gradeCount)
{
    int id,password;
    system("cls");
    p("Welcome back!\n");

    flag=1;
    do
    {if(flag)
    {
        p("Please Enter your ID : ");
        s(" %d",&id);
        p("Please enter your password : ");
        s(" %d",&password);
        flag=0;
    }else{
        p("Incorrect ID or Password please try again .\n");
        flag=1;
    }

    } while (notExistedStudent(id,password));
    p("[1] Print student transcript.\n");
    p("[2] calculate GPA.\n");
    p("Enter your choise : ");
    flag=1;
    do
    {
        if(flag)
        {
            flag=0;
        }else {
            p("invalid input please try again : ");
        }
        s(" %c",&Student_Type);
    } while (!((Student_Type=='1')||(Student_Type=='2')));
    if(Student_Type=='1')
    {
        system("cls");
        studentcourse( id);
    }else if(Student_Type=='2')
    {
        system("cls");
        // for(int i=0;i>num_courses;i++)
        // {

        // }
         char grades[num_courses][2];
        int credits[num_courses];

        for (int i = 0; i < num_courses; i++) {
            printf("Enter the grade for course %d: ", i + 1);

            scanf(" %s", grades[i]);

            printf("Enter the credit hours for course %d: ", i + 1);
            scanf("%d", &credits[i]);
        }

        float gpa = calculate_gpa(grades, credits, num_courses);

        printf("Expicted GPA is: %.2f\n", gpa);

        //float gpa = calculate_gpa(grades, credits, num_courses);
        //calculate_gpa()
    }

}

void StudentPortal(struct student students[],int studentCount,struct Grade grades[],int gradeCount ){
    system("cls");
    p("Welcome to Student Portal !\n");
    p("[1] new students \n");
    p("[2] registered students\n");
    p("Enter your choise : ");
    flag=1;
    do
    {
        if(flag)
        {
            flag=0;
        }else {
            p("invalid input please try again : ");
        }
        s(" %c",&Student_Type);
    } while (!((Student_Type=='1')||(Student_Type=='2')));

    if(Student_Type=='1')
    {
        NewStudents(students,studentCount);
    }else if(Student_Type=='2')
    {
       registeredstudents(students,studentCount,grades,gradeCount);
    }
    }

void instructorPortal(struct instructor instructors[],int instructorCount,struct Grade grades[],int gradeCount)
{
    system("cls");
    int id,password;
    p("Welcome to instructor portal!\n");
     flag=1;
    do
    {if(flag)
    {
        p("Please Enter your ID : ");
        s(" %d",&id);
        p("Please enter your password : ");
        s(" %d",&password);
        flag=0;
    }else{
        p("Incorrect ID or Password please try again .\n");
        flag=1;
    }

    } while (notExistedInstructor(id,password));
    enroll:
    system("cls");
    p("Welcome!\n");
    p("please choose a course to enter grades : \n");
    printInstructorCourses(id);
    p("Enter course ID  [-1] to finish : ");
    flag=1;
    int courseID;

    do
    {   if(flag)
        {
            s(" %d",&courseID);
            flag=0;
        }else{
            p("Invalid course id please try again : ");
            flag=1;
        }
    } while (!alreadyRegisterdcourse(id,courseID)&&courseID!=-1);
    if(courseID!=-1){
        p("Students enrolled in this course : \n");
    printRegisteredtoCourse(courseID);
    p("Enter student ID [-1] to finish : ");
    int studentID;
    flag=1;
    do
    {
        if(flag)
        {
            s(" %d",&studentID);
            flag=0;
        }else
        {
            p("Invalid ID please try again : ");
            flag=1;
        }
    } while (!alreadyExistedcourse(studentID,courseID)&&studentID!=-1);

    if(studentID!=-1)
    {
        p("Enter student grade (0-->100) : ");
    float score;
    flag=1;
    do
    {
        if(flag)
        {
            s(" %f", &score);
            flag=0;
        }else{
            p("Invalid grade please try again : ");
            flag=1;
        }
    } while (score<0.0||score>100.0);

        int gradeIndex = -1;
        for (int i = 0; i < gradeCount; i++) {
            if (grades[i].studentId == studentID && grades[i].courseId == courseID) {
                gradeIndex = i;
                break;
            }
        }
            if (gradeIndex != -1) {
                grades[gradeIndex].score = score;
                statustoGrade(grades,gradeIndex);
                printf("Grade updated successfully.\n");
            } else {
                printf("Grade not found.\n");
            }
            saveGrades(grades, gradeCount);
    }

    }
    char Option;
        printf("[1] Enter new grade.\n[0] Exit.\n");
        scanf(" %c",&Option);
        if(Option == '0')
        {
            ExitProject();
        }
        else if(Option=='1')
        {
            goto enroll;
        }
        {
            system("cls");
            return;
        }
}

void acadimicAdvisor(struct student students[],int studentCount,struct instructor instructors[],int instructorCount,struct Grade grades[],int gradeCount,struct course courses[],int courseCount)
{

    system("cls");
    p("Welcome to Advisor portal!\n");
    p("[1] students options.\n");
    p("[2] instructors options.\n");
    p("[3] Go back.\n");
    p("[0] Exit.\n");
    p("Enter your choice : ");
    flag=1;
    do
    {
        if(flag)
        {
            flag=0;
        }else {
            p("invalid input please try again : ");
        }
        s(" %c",&advisor_type);
    } while (!(advisor_type=='1'||advisor_type=='2'||advisor_type=='0'||advisor_type=='3'));
    switch (advisor_type)
    {
    case 0:
        ExitProject();
        break;
    case 3:
        system("cls");
        return;
        break;
    case '1':
        system("cls");
        p("Enter student ID : ");
        flag=1;
        int id;
        do{
            if(flag)
            {
                s("%d",&id);
                flag=0;
            }else{
                p("Invalid ID please try again : ");
                flag=1;
            }
        } while (notExistedID(id,students,studentCount));
        p("[1]Enroll students in courses.\n");
        p("[2]Withdraw course from student.\n");
        p("[3] Go back.\n");
        p("[0] Exit.\n");
        p("Enter your choice : ");
        flag=1;
        do
        {
            if(flag)
            {
                flag=0;
            }else {
                p("invalid input please try again : ");
            }
            s(" %c",&advisor_type);
        } while (!(advisor_type=='1'||advisor_type=='2'||advisor_type=='0'||advisor_type=='3'));
        switch (advisor_type)
        {
        case 0:
            ExitProject();
            break;
        case 3:
            system("cls");
            return;
            break;
        case '1':
            printf("\n--- Enroll in courses ---\n");
                    printf("Available courses:\n");
                    for (int i = 0; i < courseCount; i++) {
                        printf("%d. %s\n", courses[i].id, courses[i].name);
                    }

                    int courseId;
                    printf("Enter course ID to enroll (0 to finish): ");
                    scanf("%d", &courseId);

                    while (courseId != 0) {
                        // Find course by ID
                        int courseIndex = -1;
                        for (int i = 0; i < courseCount; i++) {
                            if (courses[i].id == courseId) {
                                courseIndex = i;
                                break;
                            }
                        }

                        if(alreadyExistedcourse(id,courseId))
                        {
                            p("Course already registered Before.\n");
                        }else {
                            grades[gradeCount].maxcourses=7;
                            registeredcourses(id);
                            if (courseIndex == -1) {
                            printf("Course not found.\n");
                            } else if(coursecount>grades[gradeCount].maxcourses)
                            {
                            p("Max number of courses reached.\n");
                            }else {
                            grades[gradeCount].numcourses++;
                            grades[gradeCount].studentId = id;
                            grades[gradeCount].courseId = courseId;
                            grades[gradeCount].score = 0.0;
                            grades[gradeCount].courseStatus[0]='r';
                            gradeCount++;
                            printf("Enrolled in course successfully.\n");
                            saveGrades(grades, gradeCount);
                        }
                        }
                        printf("Enter course ID to enroll (0 to finish): ");
                        scanf("%d", &courseId);
                    }
            break;
        case '2':
            printf("\n--- Withdrawal courses ---\n");
                    printf("Registered Courses:\n");
                    for (int i = 0; i < gradeCount; i++) {
                        if (grades[i].studentId == id) {
                            // Find course by ID
                            int courseIndex = -1;
                            for (int j = 0; j < courseCount; j++) {
                                if (courses[j].id == grades[i].courseId) {
                                    if(grades[i].courseStatus[0]=='r')
                                    {
                                        courseIndex = j;
                                    }else continue;
                                }

                            }
                            if(courseIndex!=-1)
                            printf("%d.%s\n",courses[courseIndex].id, courses[courseIndex].name);
                        }
                    }


                    //int courseId;
                    printf("Enter course ID to Withdarw (0 to finish): ");
                    scanf("%d", &courseId);
                    while (courseId != 0) {
                        // Find course by ID
                        int courseIndex = -1;
                        for (int i = 0; i < gradeCount; i++) {
                            if (grades[i].courseId == courseId ) {
                                if(grades[i].studentId==id)
                                {
                                    if(grades[i].courseStatus[0]=='r')
                                    {courseIndex = i;
                                    break;
                                    }
                                }else continue;
                            }
                        }
                        if (courseIndex == -1) {
                            printf("Course not found.\n");
                        }
                        else
                        {
                            grades[courseIndex].courseStatus[0]='w';
                            printf("course Withdraweld successfully.\n");
                            saveGrades(grades, gradeCount);

                        }
                        printf("Enter course ID to Withdraw (0 to finish): ");
                        scanf("%d", &courseId);
                    }
            break;
        default:
            break;
        }
        break;
    case '2':
        p("[1]Enter a new instructor.\n");
        p("[2]enroll courses that the instructor will teach.\n");
        p("[3] Go back.\n");
        p("[0] Exit.\n");
        p("Enter your choice : ");
        flag=1;
        do
        {
            if(flag)
            {
                flag=0;
            }else {
                p("invalid input please try again : ");
            }
            s(" %c",&advisor_type);
        } while (!(advisor_type=='1'||advisor_type=='2'||advisor_type=='0'||advisor_type=='3'));
        switch (advisor_type)
        {
        case 0:
            ExitProject();
            break;
        case 3:
            system("cls");
            return;
            break;
        case '1':
            p("Enter instructor name : ");
            s(" ");
            fgets(instructors[instructorCount].name,sizeof(instructors->name),stdin);
            instructors[instructorCount].name[strcspn(instructors[instructorCount].name, "\n")] = '\0';
            flag=1;
            int notEqual=0;
            int cpass;
            do{
                if(flag)
                {
                    p("Create a password (numbers only): ");
                    flag=0;
                }else{
                    p("Error : password doesn't match please try again : ");
                }
                s(" %d",&instructors[instructorCount].password);
                p("please confirm your password : ");
                s(" %d",&cpass);
                if(cpass==instructors[instructorCount].password)
                {
                    notEqual=0;
                }else {
                    notEqual=1;
                }

            }while(notEqual);
            instructors[instructorCount].id=instructorCount;
            p("Registeration successfully Instructor ID : %d.\n",instructors[instructorCount].id);
            saveInstructors(instructors, instructorCount++);
            break;
        case '2':
            system("cls");
            p("Enter instructor ID : ");
            flag=1;
            int id;
            do{
                if(flag)
                {
                    s("%d",&id);
                    flag=0;
                }else{
                    p("Invalid ID please try again : ");
                    flag=1;
                }
            } while (notExistedInstructorID(id));
             printf("\n--- Enroll in courses ---\n");
                    printf("Available courses:\n");
                    for (int i = 0; i < courseCount; i++) {
                        printf("%d. %s\n", courses[i].id, courses[i].name);
                    }

                    int courseId;
                    printf("Enter course ID to enroll (0 to finish): ");
                    scanf("%d", &courseId);

                    while (courseId != 0) {
                        // Find course by ID
                        int courseIndex = -1;
                        for (int i = 0; i < courseCount; i++) {
                            if (courses[i].id == courseId) {
                                courseIndex = i;
                                break;
                            }
                        }
                        if(alreadyRegisterdcourse(id,courseId))
                        {
                            p("Course already registered.\n");
                        }else if (courseIndex == -1) {
                            printf("Course not found.\n");
                        } else {
                            saveInstructorCorces(id,courseId,courses[courseIndex].name);
                            printf("Enrolled in course successfully.\n");
                        }

                        printf("Enter course ID to enroll (0 to finish): ");
                        scanf("%d", &courseId);
                    }
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }

}
//staff portal function
void staffPortal(struct student students[],int studentCount,struct instructor instructors[],int instructorCount,struct Grade grades[],int gradeCount,struct course courses[],int courseCount)
{

    system("cls");
    p("Welcome to staff portal!\n");
    p("[1] instructors\n");
    p("[2] acadimic advisor\n");
    p("[0] Exit.\n");
    p("Enter your choice : ");
    flag=1;
    do
    {
        if(flag)
        {
            flag=0;
        }else {
            p("invalid input please try again : ");
        }
        s(" %c",&Staff_type);
    } while (!(Staff_type=='1'||Staff_type=='2'||Staff_type=='0'));
    if(Staff_type == '0')
    {
        ExitProject();
    }
    else if(Staff_type=='1')
    {
        //instructor portal
        instructorPortal(instructors,instructorCount,grades,gradeCount);
    }else {
        //acadimic advisor portal
        acadimicAdvisor(students,studentCount,instructors,instructorCount,grades,gradeCount,courses,courseCount);
    }


}
// welcome function
void Welcome(struct student students[],int studentCount ,struct instructor instructors[],int instructorCount,struct Grade grades[],int gradeCount,struct course courses[],int courseCount){

    system("cls");
    system("color 70");
    p("Welcome to AASTMT !\n");
    //system mode
    p("[1]dark mode\n");
    p("[2]Light mode\n");
    p("Enter your choise : ");
    do
    {
        if(flag)
        {
            flag=0;
        }else {
            p("invalid input please try again : ");
        }
        s("%s",&ColorMode);
    } while (!((ColorMode=='1')||(ColorMode=='2')));
    if(ColorMode=='1')
    {
        system("color 07");
    }else if(ColorMode=='2')
    {
        system("color 70");
    }
    system("cls");
    p("Welcome to AASTMT !\n");
    p("[1]students portal\n");
    p("[2]staff portal\n");
    p("[0] Exit.\n");

    p("Enter your choise : ");
    flag=1;
    do
    {
        if(flag)
        {
            flag=0;
        }else {
            p("invalid input please try again : ");
        }
        s(" %c",&User_Type);
    } while (!((User_Type=='1')||(User_Type=='2')||(User_Type=='0')));
    if(User_Type == '0')
    {
        ExitProject();
    }
    else if(User_Type=='1')
    {
        //Student Portal
        StudentPortal(students,studentCount,grades,gradeCount);
    }else if(User_Type=='2')
    {
        //Staff Portal
        staffPortal(students,studentCount,instructors,instructorCount,grades,gradeCount,courses,courseCount);
    }
    }


int main ()
{
    struct instructor instructors[100];
    struct student students[100];
    struct course courses[100];
    struct Grade grades[1000];
    int gradeCount;
    gradeCount=loadGrades(grades);
    int studentCount ;
    studentCount= loadStudents(students);
    int instructorsCount ;
    instructorsCount= loadinstructors(instructors);
    int courseCount = loadCourses(courses);
    grades->maxcourses=7;
    num_courses=grades->maxcourses;
    Welcome(students,studentCount,instructors,instructorsCount,grades,gradeCount,courses,courseCount);
    //EndSystem:
    return 0;
}
