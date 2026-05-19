#include "glut.h"
#include <stdlib.h>
#include <iostream>
#include <cmath>
#include "windows.h"

using namespace std;

const double PI = 3.14159265358979323846;

// Размеры часов
const float RADIUS_OUTER = 350.0f;   // внешний радиус
const float RADIUS_INNER = 320.0f;   // внутренний радиус для делений
const float RADIUS_NUMBERS = 280.0f; // радиус для чисел

// Длины стрелок
const float HOUR_HAND_LEN = 180.0f;
const float MINUTE_HAND_LEN = 250.0f;
const float SECOND_HAND_LEN = 280.0f;

// Толщина стрелок
const float HOUR_HAND_WIDTH = 8.0f;
const float MINUTE_HAND_WIDTH = 5.0f;
const float SECOND_HAND_WIDTH = 2.0f;

// Структура для хранения времени
struct TimeData {
    int hours;
    int minutes;
    int seconds;
};

// Функция для получения текущего времени
TimeData getCurrentTime() {
    SYSTEMTIME t;
    GetLocalTime(&t);
    TimeData time;
    time.hours = t.wHour % 12;
    time.minutes = t.wMinute;
    time.seconds = t.wSecond;
    return time;
}

// Рисование круга
void drawCircle(float radius, float lineWidth, float r, float g, float b, bool fill = false) {
    glColor3f(r, g, b);
    glLineWidth(lineWidth);

    if (fill) {
        glBegin(GL_POLYGON);
    }
    else {
        glBegin(GL_LINE_LOOP);
    }

    for (int i = 0; i <= 360; i++) {
        float angle = i * PI / 180.0f;
        float x = radius * cos(angle);
        float y = radius * sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}

// Рисование стрелки с наконечником 
void drawArrow(float length, float width, float angleDeg, float r, float g, float b) {
    float angleRad = angleDeg * PI / 180.0f;

    // Вычисляем конец стрелки
    float endX = length * cos(angleRad);
    float endY = length * sin(angleRad);

    // Перпендикуляр для толщины
    float perpX = (width / 2) * cos(angleRad + PI / 2);
    float perpY = (width / 2) * sin(angleRad + PI / 2);

    // Начальная точка (центр)
    float startX = 0, startY = 0;

    // Рисуем стрелку с расширением у основания
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);

    // Основание стрелки (толстое)
    float baseWidth = width * 1.5f;
    float basePerpX = (baseWidth / 2) * cos(angleRad + PI / 2);
    float basePerpY = (baseWidth / 2) * sin(angleRad + PI / 2);

    glVertex2f(startX + basePerpX, startY + basePerpY);
    glVertex2f(startX - basePerpX, startY - basePerpY);

    // Кончик стрелки
    glVertex2f(endX, endY);

    glEnd();

    // Добавляем тонкую линию посередине 
    glColor3f(r * 0.7f, g * 0.7f, b * 0.7f);
    glLineWidth(1);
    glBegin(GL_LINES);
    glVertex2f(startX, startY);
    glVertex2f(endX, endY);
    glEnd();
}

// Простая линия (для делений)
void drawLine(float startX, float startY, float endX, float endY, float width, float r, float g, float b) {
    glColor3f(r, g, b);
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex2f(startX, startY);
    glVertex2f(endX, endY);
    glEnd();
}

// Рисование делений на циферблате
void drawTickMarks() {
    for (int i = 0; i < 60; i++) {
        float angle = i * 6.0f * PI / 180.0f;

        // Часовые деления (каждое 5-е)
        bool isHourMark = (i % 5 == 0);

        float startRadius = isHourMark ? RADIUS_INNER : RADIUS_INNER + 15;
        float endRadius = RADIUS_OUTER;

        float startX = startRadius * cos(angle);
        float startY = startRadius * sin(angle);
        float endX = endRadius * cos(angle);
        float endY = endRadius * sin(angle);

        float lineWidth = isHourMark ? 4.0f : 2.0f;
        float r = isHourMark ? 1.0f : 0.7f;
        float g = isHourMark ? 0.8f : 0.7f;
        float b = isHourMark ? 0.2f : 0.7f;

        drawLine(startX, startY, endX, endY, lineWidth, r, g, b);
    }
}

// Рисование чисел на циферблате
void drawNumbers() {
    glColor3f(1.0f, 0.8f, 0.2f);

    for (int i = 1; i <= 12; i++) {
        // Угол: 12 часов = 90 градусов, далее по часовой
        float angle = (90 - i * 30) * PI / 180.0f;
        float x = RADIUS_NUMBERS * cos(angle);
        float y = RADIUS_NUMBERS * sin(angle);

        // Смещение для центрирования текста
        glRasterPos2f(x - 12, y - 12);

        char number[3]; //для преобразования числа в строку
        sprintf_s(number, sizeof(number), "%d", i);
 
        for (char* c = number; *c != '\0'; c++) {
            glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, *c);
        }
    }
}

void drawCenterPin() {
    // Внешнее кольцо
    drawCircle(15, 3, 1.0f, 0.8f, 0.2f, false);
    // Внутренний круг
    drawCircle(8, 1, 0.9f, 0.2f, 0.2f, true);
    
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(3);
    glBegin(GL_POINTS);
    glVertex2f(3, 3);
    glEnd();
}

// Рисование декоративной рамки
void drawDecorativeFrame() {
    // Внешняя рамка
    drawCircle(RADIUS_OUTER + 15, 5, 0.5f, 0.3f, 0.1f, false);

    // Декоративные точки по окружности
    glPointSize(3);
    glColor3f(0.8f, 0.6f, 0.2f);
    glBegin(GL_POINTS);
    for (int i = 0; i < 72; i++) {
        float angle = i * 5.0f * PI / 180.0f;
        float x = (RADIUS_OUTER + 8) * cos(angle);
        float y = (RADIUS_OUTER + 8) * sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}

// Рисование стрелок
void drawHands(const TimeData& time) {
    // Секундная стрелка
    float secondAngle = 90 - time.seconds * 6;
    // Минутная стрелка 
    float minuteAngle = 90 - (time.minutes * 6 + time.seconds * 0.1);
    // Часовая стрелка 
    float hourAngle = 90 - (time.hours * 30 + time.minutes * 0.5 + time.seconds * (30.0 / 3600.0));
    
    drawArrow(SECOND_HAND_LEN, SECOND_HAND_WIDTH, secondAngle, 1.0f, 0.2f, 0.2f);

    drawArrow(MINUTE_HAND_LEN, MINUTE_HAND_WIDTH, minuteAngle, 0.2f, 0.3f, 1.0f);

    drawArrow(HOUR_HAND_LEN, HOUR_HAND_WIDTH, hourAngle, 0.2f, 0.8f, 0.2f);
}

// Основная функция отрисовки
void myDisplay() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Получаем текущее время
    TimeData currentTime = getCurrentTime();

    // Рисуем циферблат (фон)
    drawCircle(RADIUS_OUTER, 1, 0.96f, 0.93f, 0.82f, true);

    // Декоративная рамка
    drawDecorativeFrame();

    // Внешний ободок
    drawCircle(RADIUS_OUTER, 4, 0.7f, 0.5f, 0.2f, false);
    drawCircle(RADIUS_OUTER - 5, 2, 0.5f, 0.4f, 0.1f, false);

    // Рисуем деления
    drawTickMarks();

    // Рисуем числа
    drawNumbers();

    // Рисуем стрелки
    drawHands(currentTime);

    // Центральная кнопка
    drawCenterPin();

    // Дополнительный декоративный элемент - внутренний круг
    drawCircle(40, 1, 0.5f, 0.4f, 0.2f, false);

    glFlush();
}

// Таймер для обновления времени
void Timer(int) {
    glutPostRedisplay();
    glutTimerFunc(16, Timer, 0);  // ~60 FPS для плавного движения секундной стрелки
}

void myInit() {
    glClearColor(1, 1, 1, 1);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-450, 450, -450, 450);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Аналоговые часы - Лабораторная работа №6");

    glutDisplayFunc(myDisplay);
    glutTimerFunc(0, Timer, 0);

    myInit();

    glutMainLoop();
    return 0;
}