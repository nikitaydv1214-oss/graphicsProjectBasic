#include <graphics.h>


int main() {
    int gd = DETECT, gm;

    initgraph(&gd, &gm, "");

    
    circle(300, 200, 100);

    
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);  
    outtextxy(250, 350, "Nikita Yadav");  

    getch();
    closegraph();
    return 0;
}

