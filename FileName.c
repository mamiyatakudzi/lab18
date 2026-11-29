#define _CRT_SECURE_NO_WARNINGS
#define STR_LEN 50
#define BUF_LEN 120
#define SCREEN_W 80
#include <stdio.h>
#include <math.h>
#include <time.h>
#include <string.h>
#include <locale.h>

struct point {
    float x;
    float y;
    char name;
};
typedef struct point Point;

struct employee {
    char surname[STR_LEN];
    char name[STR_LEN];
    char patronymic[STR_LEN];
    char gender[STR_LEN];
    char position[STR_LEN];
    int birth_day;
    int birth_month;
    int birth_year;
};
typedef struct employee Employee;

void put_point(Point z);
float dist(Point z, Point w);
Point mid_point(Point z, Point w);
int quarter(Point z);
void task2_time(void);
void print_center_box(char msg[]);
void task3_employee(int cur_year);

int main(void)
{
    setlocale(LC_ALL, ".utf-8");

    Point a = { 1.0f, 2.0f, 'A' };
    Point b;
    b.name = 'B';
    b.x = 5.0f;
    b.y = -3.0f;

    printf("=== ЗАДАНИЕ 1 ===\n");
    put_point(a);
    printf("\n");
    put_point(b);
    printf("\n");

    Point p1, p2, m;
    printf("Введие имя и координаты первой точки (например C 2.0 4.0): ");
    scanf(" %c %f %f", &p1.name, &p1.x, &p1.y);

    printf("Введите имя и координаты второй точки (например D 6.0 -2.0): ");
    scanf(" %c %f %f", &p2.name, &p2.x, &p2.y);

    printf("Расстояние между %c и %c = %.2f\n", p1.name, p2.name, dist(p1, p2));

    m = mid_point(p1, p2);
    printf("Середина отрезка: ");
    put_point(m);
    printf("\n");

    int q = quarter(m);
    if (q > 0)
        printf("Точка %c находится в %d-й координатной четверти.\n", m.name, q);
    else
        printf("Точка %c лежит на координатной оси.\n", m.name);

    printf("\n=== ЗАДАНИЕ 2 ===\n");
    task2_time();

    time_t t = time(NULL);
    struct tm* now = localtime(&t);
    int current_year = now->tm_year + 1900;

    printf("\n=== ЗАДАНИЕ 3 (Вариант 27) ===\n");
    task3_employee(current_year);

    return 0;
}

void put_point(Point z)
{
    printf("point %c (%.1f, %.1f)", z.name, z.x, z.y);
}

float dist(Point z, Point w)
{
    return sqrtf((w.x - z.x) * (w.x - z.x) + (w.y - z.y) * (w.y - z.y));
}

Point mid_point(Point z, Point w)
{
    Point mid;
    mid.name = 'M';
    mid.x = (z.x + w.x) / 2.0f;
    mid.y = (z.y + w.y) / 2.0f;
    return mid;
}

int quarter(Point z)
{
    if (z.x > 0 && z.y > 0) return 1;
    if (z.x < 0 && z.y > 0) return 2;
    if (z.x < 0 && z.y < 0) return 3;
    if (z.x > 0 && z.y < 0) return 4;
    return 0;
}

void task2_time(void)
{
    struct tm* mytime;
    time_t t;
    t = time(NULL);
    mytime = localtime(&t);

    printf("московское время %02d:%02d:%02d\n",
        mytime->tm_hour, mytime->tm_min, mytime->tm_sec);

    int days_in_month[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    int year = mytime->tm_year + 1900;
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
    {
        days_in_month[1] = 29;
    }

    int d = days_in_month[mytime->tm_mon] - mytime->tm_mday;
    int m = 11 - mytime->tm_mon;

    char info[BUF_LEN];
    sprintf(info, "до конца месяца %d дней, до конца года %d месяцев", d, m);
    print_center_box(info);
}

void print_center_box(char msg[])
{
    int len = strlen(msg);
    int box_w = len + 4;
    int left_pad = (SCREEN_W - box_w) / 2;
    int i;

    for (i = 0; i < left_pad; i++) printf(" ");
    for (i = 0; i < box_w; i++) printf("*");
    printf("\n");

    for (i = 0; i < left_pad; i++) printf(" ");
    printf("* %s *\n", msg);

    for (i = 0; i < left_pad; i++) printf(" ");
    for (i = 0; i < box_w; i++) printf("*");
    printf("\n");
}

void task3_employee(int cur_year)
{
    Employee emp;

    printf("введите фамилию: ");
    scanf("%49s", emp.surname);
    printf("Введите имя: ");
    scanf("%49s", emp.name);
    printf("Введите отчество: ");
    scanf("%49s", emp.patronymic);
    printf("Введите пол (М или Ж): ");
    scanf("%49s", emp.gender);
    printf("Введите должность: ");
    scanf("%49s", emp.position);
    printf("введите дату рождения (день месяц год через пробел): ");
    scanf("%d %d %d", &emp.birth_day, &emp.birth_month, &emp.birth_year);

    printf("\nсотрудник: %s %s %s, пол: %s, должность: %s, дата рождения: %02d.%02d.%d\n",
        emp.surname, emp.name, emp.patronymic, emp.gender, emp.position,
        emp.birth_day, emp.birth_month, emp.birth_year);

    int age = cur_year - emp.birth_year;
    if (strcmp(emp.position, "инженер") == 0 || strcmp(emp.position, "Инженер") == 0)
    {
        if (((strcmp(emp.gender, "М") == 0 || strcmp(emp.gender, "м") == 0) && age > 65) ||
            ((strcmp(emp.gender, "Ж") == 0 || strcmp(emp.gender, "ж") == 0) && age > 60))
        {
            printf("Статус: инженер пенсионного возраста (возраст: %d).\n", age);
        }
        else
        {
            printf("статус инженер не пенсионного возраста (возраст: %d).\n", age);
        }
    }
    else
    {
        printf("сотрудник не является инженером.\n");
    }
}
