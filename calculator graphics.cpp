#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Calculator button structure
struct Button {
    int left, top, right, bottom;
    char label[10];
    int color;
};

// Function prototypes
void drawCalculator();
void drawButton(Button btn);
int checkButtonClick(int x, int y);
double evaluateExpression(char* expression);
void handleButtonClick(int buttonIndex);
void clearDisplay();
void appendToDisplay(char* text);
void calculateResult();

// Global variables
char display[50] = "0";
double result = 0;
int lastOperation = 0; // 0=none, 1=add, 2=subtract, 3=multiply, 4=divide

// Student information
char studentName[] = "Nikita Yadav";
char rollNo[] = "240010130094";

// Calculator buttons
Button buttons[] = {
    {50, 200, 100, 250, "7", LIGHTGRAY},
    {110, 200, 160, 250, "8", LIGHTGRAY},
    {170, 200, 220, 250, "9", LIGHTGRAY},
    {230, 200, 280, 250, "/", CYAN},
    {290, 200, 340, 250, "C", RED},
    
    {50, 260, 100, 310, "4", LIGHTGRAY},
    {110, 260, 160, 310, "5", LIGHTGRAY},
    {170, 260, 220, 310, "6", LIGHTGRAY},
    {230, 260, 280, 310, "*", CYAN},
    {290, 260, 340, 310, "CE", RED},
    
    {50, 320, 100, 370, "1", LIGHTGRAY},
    {110, 320, 160, 370, "2", LIGHTGRAY},
    {170, 320, 220, 370, "3", LIGHTGRAY},
    {230, 320, 280, 370, "-", CYAN},
    {290, 320, 340, 370, "=", GREEN},
    
    {50, 380, 100, 430, "0", LIGHTGRAY},
    {110, 380, 160, 430, ".", LIGHTGRAY},
    {170, 380, 220, 430, "+/-", LIGHTGRAY},
    {230, 380, 280, 430, "+", CYAN},
    {290, 380, 340, 430, "sqrt", MAGENTA}
};

int totalButtons = sizeof(buttons) / sizeof(buttons[0]);

int main() {
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "C:\\Dev-Cpp\\MinGW64\\lib\\libbgi.a");
    
    // Set background color
    setbkcolor(WHITE);
    cleardevice();
    
    drawCalculator();
    
    int x, y;
    while (true) {
        if (ismouseclick(WM_LBUTTONDOWN)) {
            getmouseclick(WM_LBUTTONDOWN, x, y);
            int buttonIndex = checkButtonClick(x, y);
            if (buttonIndex != -1) {
                handleButtonClick(buttonIndex);
            }
        }
        delay(100);
    }
    
    getch();
    closegraph();
    return 0;
}

void drawCalculator() {
    // Draw main calculator frame
    setcolor(DARKGRAY);
    setfillstyle(SOLID_FILL, LIGHTGRAY);
    bar(30, 80, 360, 450);
    
    // Draw display area
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, WHITE);
    bar(40, 90, 350, 160);
    rectangle(40, 90, 350, 160);
    
    // Draw display text
    setcolor(BLACK);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(45, 125, display);
    
    // Draw all buttons
    for (int i = 0; i < totalButtons; i++) {
        drawButton(buttons[i]);
    }
    
    // Draw title
    setcolor(BLUE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);
    outtextxy(100, 40, "Calculator");
    
    // Draw student information
    setcolor(DARKGRAY);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    
    // Draw name
    char nameLabel[50];
    sprintf(nameLabel, "Name: %s", studentName);
    outtextxy(40, 450, nameLabel);
    
    // Draw roll number
    char rollLabel[50];
    sprintf(rollLabel, "Roll No: %s", rollNo);
    outtextxy(40, 470, rollLabel);
}

void drawButton(Button btn) {
    setcolor(DARKGRAY);
    setfillstyle(SOLID_FILL, btn.color);
    bar(btn.left, btn.top, btn.right, btn.bottom);
    rectangle(btn.left, btn.top, btn.right, btn.bottom);
    
    setcolor(BLACK);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    int textWidth = textwidth(btn.label);
    int textHeight = textheight(btn.label);
    int centerX = btn.left + (btn.right - btn.left - textWidth) / 2;
    int centerY = btn.top + (btn.bottom - btn.top - textHeight) / 2;
    
    outtextxy(centerX, centerY, btn.label);
}

int checkButtonClick(int x, int y) {
    for (int i = 0; i < totalButtons; i++) {
        if (x >= buttons[i].left && x <= buttons[i].right &&
            y >= buttons[i].top && y <= buttons[i].bottom) {
            return i;
        }
    }
    return -1;
}

void handleButtonClick(int buttonIndex) {
    char buttonText[10];
    strcpy(buttonText, buttons[buttonIndex].label);
    
    // Visual feedback - change button color temporarily
    int originalColor = buttons[buttonIndex].color;
    buttons[buttonIndex].color = YELLOW;
    drawButton(buttons[buttonIndex]);
    delay(150);
    buttons[buttonIndex].color = originalColor;
    drawButton(buttons[buttonIndex]);
    
    // Handle different button types
    if (strcmp(buttonText, "C") == 0) {
        clearDisplay();
    }
    else if (strcmp(buttonText, "CE") == 0) {
        clearDisplay();
        result = 0;
        lastOperation = 0;
    }
    else if (strcmp(buttonText, "=") == 0) {
        calculateResult();
    }
    else if (strcmp(buttonText, "+/-") == 0) {
        // Toggle positive/negative
        if (strlen(display) > 0 && display[0] != '0') {
            if (display[0] == '-') {
                // Remove minus sign
                memmove(display, display + 1, strlen(display));
            } else {
                // Add minus sign
                memmove(display + 1, display, strlen(display) + 1);
                display[0] = '-';
            }
        }
    }
    else if (strcmp(buttonText, "sqrt") == 0) {
        // Square root operation
        double value = atof(display);
        if (value >= 0) {
            value = sqrt(value);
            sprintf(display, "%.6f", value);
            // Remove trailing zeros
            char *dot = strchr(display, '.');
            if (dot) {
                char *p = display + strlen(display) - 1;
                while (p > dot && *p == '0') *p-- = '\0';
                if (p == dot) *p = '\0';
            }
        } else {
            strcpy(display, "Error");
        }
    }
    else if (strchr("+-*/", buttonText[0]) != NULL) {
        // Operation buttons
        if (lastOperation != 0) {
            calculateResult();
        }
        result = atof(display);
        lastOperation = (buttonText[0] == '+') ? 1 : 
                       (buttonText[0] == '-') ? 2 : 
                       (buttonText[0] == '*') ? 3 : 4;
        clearDisplay();
    }
    else {
        // Number or decimal point
        if (strcmp(display, "0") == 0 && buttonText[0] != '.') {
            strcpy(display, buttonText);
        } else {
            strcat(display, buttonText);
        }
    }
    
    // Update display
    drawCalculator();
}

void clearDisplay() {
    strcpy(display, "0");
}

void appendToDisplay(char* text) {
    if (strcmp(display, "0") == 0) {
        strcpy(display, text);
    } else {
        strcat(display, text);
    }
}

void calculateResult() {
    double currentValue = atof(display);
    double calculatedResult = 0;
    
    switch (lastOperation) {
        case 1: // Addition
            calculatedResult = result + currentValue;
            break;
        case 2: // Subtraction
            calculatedResult = result - currentValue;
            break;
        case 3: // Multiplication
            calculatedResult = result * currentValue;
            break;
        case 4: // Division
            if (currentValue != 0) {
                calculatedResult = result / currentValue;
            } else {
                strcpy(display, "Error");
                lastOperation = 0;
                return;
            }
            break;
        default:
            calculatedResult = currentValue;
            break;
    }
    
    // Format the result
    if (fabs(calculatedResult - (int)calculatedResult) < 1e-10) {
        // Integer result
        sprintf(display, "%d", (int)calculatedResult);
    } else {
        // Decimal result
        sprintf(display, "%.6f", calculatedResult);
        // Remove trailing zeros
        char *dot = strchr(display, '.');
        if (dot) {
            char *p = display + strlen(display) - 1;
            while (p > dot && *p == '0') *p-- = '\0';
            if (p == dot) *p = '\0';
        }
    }
    
    result = calculatedResult;
    lastOperation = 0;
}
