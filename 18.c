#include <stdio.h>
#include <locale.h>

// Прототипы функций
void z1_points();
void put_point(float x, float y, char name);
float dist(float x1, float y1, float x2, float y2);
void point_quarter(float x, float y, char name);

void z2_time();
void z2_3_center();
void z3_employees();

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;

    do {
        printf("\n1 - Задание 1 (точки)\n");
        printf("2 - Задание 2 и 2.2 (время и даты)\n");
        printf("3 - Задание 2.3 (центрирование и окно)\n");
        printf("4 - Задание 3, вариант 6 (сотрудники, май)\n");
        printf("0 - Выход\n");
        printf("Выбор: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода\n");
            break;
        }

        switch (choice) {
            case 1:
                z1_points();
                break;
            case 2:
                z2_time();
                break;
            case 3:
                z2_3_center();
                break;
            case 4:
                z3_employees();
                break;
            case 0:
                printf("Выход\n");
                break;
            default:
                printf("Неверный выбор\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

void z1_points() {
    float x1 = 1.0f, y1 = 2.0f;
    char n1 = 'A';
    float x2 = 5.0f, y2 = -3.0f;
    char n2 = 'B';
    float ux, uy, vx, vy, mx, my;
    char uname, vname;

    printf("Точка 1: ");
    put_point(x1, y1, n1);
    printf("\n");

    printf("Точка 2: ");
    put_point(x2, y2, n2);
    printf("\n");

    printf("Расстояние: %.2f\n", dist(x1, y1, x2, y2));

    printf("Введите имя (1 символ) и координаты x, y первой точки: ");
    if (scanf(" %c %f %f", &uname, &ux, &uy) != 3) {
        printf("Ошибка ввода\n");
        return;
    }

    printf("Введите имя (1 символ) и координаты x, y второй точки: ");
    if (scanf(" %c %f %f", &vname, &vx, &vy) != 3) {
        printf("Ошибка ввода\n");
        return;
    }

    mx = (ux + vx) / 2.0f;
    my = (uy + vy) / 2.0f;
    printf("Середина отрезка: ");
    put_point(mx, my, 'M');
    printf("\n");

    point_quarter(ux, uy, uname);
    point_quarter(vx, vy, vname);
}

void put_point(float x, float y, char name) {
    printf("point %c (%.1f, %.1f)", name, x, y);
}

float dist(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    float s = dx * dx + dy * dy;
    float r = 0.0f;

    while (r * r < s) {
        r = r + 0.001f;
    }
    return r;
}

void point_quarter(float x, float y, char name) {
    if (x > 0.0f && y > 0.0f) {
        printf("Точка %c в I четверти\n", name);
    } else if (x < 0.0f && y > 0.0f) {
        printf("Точка %c во II четверти\n", name);
    } else if (x < 0.0f && y < 0.0f) {
        printf("Точка %c в III четверти\n", name);
    } else if (x > 0.0f && y < 0.0f) {
        printf("Точка %c в IV четверти\n", name);
    } else {
        printf("Точка %c на оси или в начале координат\n", name);
    }
}

void z2_time() {
    int hour = 22, min = 35, sec = 0;
    int mday = 14, mon = 12, year = 2026;
    int wday = 1, yday = 348; // wday: 0=вс..6=сб, yday: 1..366
    char *days[7] = {
        "воскресенье", "понедельник", "вторник",
        "среда", "четверг", "пятница", "суббота"
    };
    char *months[12] = {
        "января", "февраля", "марта", "апреля", "мая", "июня",
        "июля", "августа", "сентября", "октября", "ноября", "декабря"
    };
    char *roman[12] = {
        "I", "II", "III", "IV", "V", "VI",
        "VII", "VIII", "IX", "X", "XI", "XII"
    };
    int days_in_month[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int total_days, days_to_sun, rem_hours, d_sun, h_sun;
    int cur_min, start_min, end_min, rem_sec;
    char *season;

    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        days_in_month[1] = 29;
        total_days = 366;
    } else {
        total_days = 365;
    }

    printf("Время: %02d:%02d:%02d\n", hour, min, sec);
    printf("1. День недели: %s\n", days[wday]);
    printf("2. Дата: %02d.%02d.%04d\n", mday, mon, year);
    printf("3. Дата: %d %s\n", mday, months[mon - 1]);
    printf("4. сегодня %d-й день %d года\n", yday, year);

    days_to_sun = (7 - wday) % 7;
    if (days_to_sun == 0 && (hour > 0 || min > 0 || sec > 0)) {
        days_to_sun = 7;
    }
    rem_hours = days_to_sun * 24 - hour;
    if (min > 0 || sec > 0) {
        rem_hours = rem_hours - 1;
    }
    if (rem_hours < 0) {
        rem_hours = 0;
    }
    d_sun = rem_hours / 24;
    h_sun = rem_hours % 24;
    printf("5. до воскресенья %d дней и %d часов\n", d_sun, h_sun);

    cur_min = hour * 60 + min;
    start_min = 8 * 60;
    if (cur_min >= start_min) {
        printf("6. с первой пары прошло %d часов %d минут\n",
               (cur_min - start_min) / 60, (cur_min - start_min) % 60);
    } else {
        printf("6. первая пара ещё не началась\n");
    }

    printf("7. до Нового года осталось %d месяцев и %d дней\n",
           12 - mon, total_days - yday);

    end_min = start_min + 95;
    if (cur_min < end_min || (cur_min == end_min && sec == 0)) {
        rem_sec = (end_min - cur_min) * 60 - sec;
        if (rem_sec < 0) {
            rem_sec = 0;
        }
        printf("8. до конца пары %d минут и %d секунд\n", rem_sec / 60, rem_sec % 60);
    } else {
        printf("8. первая пара уже закончилась\n");
    }

    printf("9. до конца месяца %d дней, до конца года %d месяцев\n",
           days_in_month[mon - 1] - mday, 12 - mon);
    printf("10. Месяц и год: %s %d\n", roman[mon - 1], year);

    if (mon == 12 || mon == 1 || mon == 2) {
        season = "Зима";
    } else if (mon >= 3 && mon <= 5) {
        season = "Весна";
    } else if (mon >= 6 && mon <= 8) {
        season = "Лето";
    } else {
        season = "Осень";
    }
    printf("11. %s, год: %02d\n", season, year % 100);
}

void z2_3_center() {
    char msg[81];
    char line[82];
    int len = 0;
    int left, right, i, box_left;

    printf("Введите сообщение (до 60 символов): ");
    if (scanf(" %60[^\n]", msg) != 1) {
        printf("Ошибка ввода\n");
        return;
    }

    while (msg[len] != '\0') {
        len++;
    }
    if (len > 80) {
        len = 80;
    }

    left = (80 - len) / 2;
    right = 80 - len - left;

    for (i = 0; i < left; i++) {
        line[i] = '*';
    }
    for (i = 0; i < len; i++) {
        line[left + i] = msg[i];
    }
    for (i = 0; i < right; i++) {
        line[left + len + i] = '*';
    }
    line[80] = '\0';

    sprintf(line, "%s", line);
    printf("\n%s\n\n", line);

    box_left = (80 - 10) / 2;
    for (i = 0; i < box_left; i++) {
        printf(" ");
    }
    printf("+--------+\n");

    for (i = 0; i < box_left; i++) {
        printf(" ");
    }
    printf("|  ОКНО  |\n");

    for (i = 0; i < box_left; i++) {
        printf(" ");
    }
    printf("+--------+\n");
}

void z3_employees() {
    char surname[5][50];
    char name[5][50];
    char patronymic[5][50];
    char position[5][50];
    float salary[5];
    int day[5];
    int month[5];
    int year[5];
    int i, found = 0;

    printf("Введите данные о 5 сотрудниках:\n");
    for (i = 0; i < 5; i++) {
        printf("\nСотрудник %d:\n", i + 1);
        printf("Фамилия: ");
        scanf("%49s", surname[i]);
        printf("Имя: ");
        scanf("%49s", name[i]);
        printf("Отчество: ");
        scanf("%49s", patronymic[i]);
        printf("Должность: ");
        scanf("%49s", position[i]);
        printf("Зарплата: ");
        scanf("%f", &salary[i]);
        printf("Дата рождения (день месяц год): ");
        scanf("%d %d %d", &day[i], &month[i], &year[i]);
    }

    printf("\nСотрудники, родившиеся в мае:\n");
    for (i = 0; i < 5; i++) {
        if (month[i] == 5) {
            printf("%s %s %s | %s | %.2f | %02d.%02d.%04d\n",
                   surname[i], name[i], patronymic[i],
                   position[i], salary[i],
                   day[i], month[i], year[i]);
            found = 1;
        }
    }

    if (found == 0) {
        printf("Таких сотрудников нет\n");
    }
}
