#include <stdio.h>
#include <string.h>
#include <ctype.h>

struct Student {
    char id[10];
    char name[20];
    int marks[5];
    int total;
    float percentage;
    char grade[3];
    float cgpa;
};

/* Function Prototypes */

void Result(struct Student *s);
void Grade(struct Student *s);
void print(struct Student s[], int n);
int isValidID(char id[], struct Student s[], int count);
float CGPA(char grade[]);
void display(struct Student s[], int n);
int isValidName(char name[]);
int isValidMarks(int m);

int isValidID(char id[], struct Student s[], int count) {
    for (int i = 0; id[i]; i++) {
        if (!isalnum(id[i]))
            return 0;
    }
    for (int i = 0; i < count; i++) {
        if (strcmp(id, s[i].id) == 0)
            return 0;
    }
    return 1;
}

int isValidName(char name[]) {
    for (int i = 0; name[i]; i++) {
        if (!isalpha(name[i]))
            return 0;
    }
    return 1;
}

int isValidMarks(int m) {
    return (m >= 0 && m <= 100);
}

// Compute Total & Percentage 
void Result(struct Student *s) {
    s->total = 0;
    for (int i = 0; i < 5; i++)
        s->total += s->marks[i];

    s->percentage = s->total / (float)5;
    Grade(s);
    s->cgpa = CGPA(s->grade);
}

void Grade(struct Student *s) {
    float p = s->percentage;

    if (p >= 90) 
    strcpy(s->grade, "O");
    else if (p >= 85) 
    strcpy(s->grade, "A+");
    else if (p >= 75) 
    strcpy(s->grade, "A");
    else if (p >= 65) 
    strcpy(s->grade, "B+");
    else if (p >= 60) 
    strcpy(s->grade, "B");
    else if (p >= 55) 
    strcpy(s->grade, "C");
    else if (p >= 50) 
    strcpy(s->grade, "D");
    else strcpy(s->grade, "F");
}

float CGPA(char grade[]) {
    if (strcmp(grade, "O") == 0)
 
    return 10.0;
    else if (strcmp(grade, "A+") == 0)
 
    return 9.0;
    else if (strcmp(grade, "A") == 0)
 
    return 8.0;
    else if (strcmp(grade, "B+") == 0)

    return 7.0;
    else if (strcmp(grade, "B") == 0)
 
    return 6.0;
    else if (strcmp(grade, "C") == 0)
 
    return 5.0;
    else if (strcmp(grade, "D") == 0)
 
    return 4.0;
    else 
    return 0.0;
}

// Display Report 
void display(struct Student s[], int n) {
    printf("\n---------------------------------------------------------------------------------\n");
    printf("ID\tName\t\tTotal\tPercentage\tGrade\tCGPA\n");
    printf("---------------------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%s\t%-10s\t%d\t%.2f\t\t%s\t%.1f\n",
               s[i].id, s[i].name, s[i].total,
               s[i].percentage, s[i].grade, s[i].cgpa);
    }
}

void print(struct Student s[], int n) {
    float sum = 0, max = s[0].percentage, min = s[0].percentage;
    int gradeCount[8];
    for(int i=0;i<8;i++)
    {
        gradeCount[i]=0;
    }

    for (int i = 0; i < n; i++) {
        sum += s[i].percentage;
        if (s[i].percentage > max) max = s[i].percentage;
        if (s[i].percentage < min) min = s[i].percentage;

        if (strcmp(s[i].grade, "O") == 0) gradeCount[0]++;
        else if (strcmp(s[i].grade, "A+") == 0) gradeCount[1]++;
        else if (strcmp(s[i].grade, "A") == 0) gradeCount[2]++;
        else if (strcmp(s[i].grade, "B+") == 0) gradeCount[3]++;
        else if (strcmp(s[i].grade, "B") == 0) gradeCount[4]++;
        else if (strcmp(s[i].grade, "C") == 0) gradeCount[5]++;
        else if (strcmp(s[i].grade, "D") == 0) gradeCount[6]++;
        else gradeCount[7]++;
    }

    printf("\nAverage percentage: %.2f\n", sum / n);
    printf("Highest Percentage: %.2f\n", max);
    printf("Lowest Percentage: %.2f\n", min);

    printf("\nGrade Distribution:\n");
    printf("O:%d A+:%d A:%d B+:%d B:%d C:%d D:%d F:%d\n",
           gradeCount[0], gradeCount[1], gradeCount[2],
           gradeCount[3], gradeCount[4], gradeCount[5],
           gradeCount[6], gradeCount[7]);
}

int main() {
    struct Student s[100];
    int n;

    FILE *f = fopen("studentdetails.txt", "r");
    if (!f) {
        printf("Error opening file!\n");
        return 1;
    }

    fscanf(f, "%d", &n);

    for (int i = 0; i < n; i++) {
        fscanf(f, "%s %s", s[i].id, s[i].name);

        if (!isValidID(s[i].id, s, i) || !isValidName(s[i].name)) {
            printf("Invalid data for student %d\n", i + 1);
            return 1;
        }

        for (int j = 0; j < 5; j++) {
            fscanf(f, "%d", &s[i].marks[j]);
            if (!isValidMarks(s[i].marks[j])) {
                printf("Invalid marks for  %s\n", s[i].id);
                return 1;
            }
        }

        Result(&s[i]);
    }

    fclose(f);

    display(s, n);
    print(s, n);

    return 0;
}
