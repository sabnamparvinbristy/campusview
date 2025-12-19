#include<windows.h>
#include <GL/glut.h>
#include <stdlib.h>
#include<math.h>

static float tp3 = 0;
static float bm = 350.0;
float spin = 0.0;

GLfloat tx = 5;
GLfloat ty = 5;

int isDay = 1;
int busMoving = 0;
void circle(GLfloat rx, GLfloat ry, GLfloat x, GLfloat y)
{
    int i;
    float rad = 0;
    glBegin(GL_POLYGON);
    glVertex2f(x, y);
    for (i = 0; i <= 360; i++) {
        rad = i * (3.1416 / 180);
        glVertex2f(x + rx * cos(rad), y + ry * sin(rad));
    }
    glEnd();
}

void sun()
{
    glPushMatrix();
    glTranslated(270, 260, 0);
    if(isDay) {
        glColor3f(1.0, 0.76, 0.3);
        circle(20, 30, 0, 0);
    } else {
        glColor3f(0.8, 0.8, 0.9);
        circle(15, 25, 0, 0);
        glColor3f(0.3, 0.3, 0.5);
        circle(3, 4, -5, 5);
        circle(2, 3, 8, 8);
        circle(2, 2, 5, -7);
    }
    glPopMatrix();
}

void stars() {
    if(!isDay) {
        glColor3f(1.0, 1.0, 1.0);
        circle(1, 1, -280, 280);
        circle(1, 1, -200, 250);
        circle(1, 1, -150, 280);
        circle(1, 1, -100, 260);
        circle(1, 1, -50, 270);
        circle(1, 1, 0, 280);
        circle(1, 1, 50, 250);
        circle(1, 1, 100, 270);
        circle(1, 1, 150, 260);
        circle(1, 1, 200, 280);
        circle(1, 1, 250, 250);
        circle(1, 1, 280, 270);

        circle(1, 1, -250, 200);
        circle(1, 1, -180, 220);
        circle(1, 1, -120, 210);
        circle(1, 1, -80, 230);
        circle(1, 1, 20, 200);
        circle(1, 1, 80, 220);
        circle(1, 1, 120, 210);
        circle(1, 1, 180, 230);
        circle(1, 1, 220, 200);
    }
}

void make_cloud(int x, int y)
{
    if(isDay) {
        glColor3f(1.0, 1.0, 1.0);
    } else {
        glColor3f(0.4, 0.4, 0.5);
    }
    circle(10, 10, x, y);
    circle(10, 10, x + 10, y);
    circle(10, 10, x + 30, y);
    circle(10, 10, x + 5, y - 10);
    circle(10, 10, x + 20, y - 10);
    circle(10, 10, x + 5, y + 10);
    circle(10, 10, x + 20, y + 10);
}

void cloud_move_right(GLfloat t) {
    tp3 = tp3 + t;
    if (tp3 > 600)
        tp3 = -300;
    glutPostRedisplay();
}

void cloud()
{
    glPushMatrix();
    glTranslatef(tp3, 0, 0);
    make_cloud(-300, 280);
    make_cloud(-500, 280);
    make_cloud(-200, 250);
    make_cloud(-400, 250);
    make_cloud(200, 250);
    make_cloud(-100, 250);
    make_cloud(-350, 230);
    glPopMatrix();
    cloud_move_right(.1);
}

void rectangle(int x, int y, int x1, int y1)
{
    glBegin(GL_QUADS);
    glVertex2d(x, y);
    glVertex2d(x, y1);
    glVertex2d(x1, y1);
    glVertex2d(x1, y);
    glEnd();
}

void rectangle1(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
    glBegin(GL_QUADS);
    glVertex2d(x1, y1);
    glVertex2d(x3, y3);
    glVertex2d(x4, y4);
    glVertex2d(x2, y2);
    glEnd();
}

void triangle(int x, int y, int x1, int x2, int y1)
{
    glBegin(GL_POLYGON);
    glVertex2d(x, y);
    glVertex2d(x1, y);
    glVertex2d(x2, y1);
    glEnd();
}

void streetLight(int x, int y) {
    // Pole
    if(isDay) {
        glColor3f(0.4, 0.4, 0.4);
    } else {
        glColor3f(0.0, 0.0, 0.0);
    }
    rectangle(x - 1, y, x + 1, y + 180);

    // Light housing
    if(isDay) {
        glColor3f(0.3, 0.3, 0.3);
    } else {
        glColor3f(0.0, 0.0, 0.0);
    }
    rectangle(x - 4, y + 180, x + 4, y + 185);

    // Light bulb
    if (!isDay) {
        glColor3f(1.0, 1.0, 0.7);
        circle(5, 3, x, y + 182);

        glColor4f(1.0, 1.0, 0.5, 0.3);
        circle(8, 6, x, y + 182);
    } else {
        glColor3f(0.2, 0.2, 0.2);
        circle(4, 2, x, y + 182);
    }

    // Pole base
    if(isDay) {
        glColor3f(0.5, 0.5, 0.5);
    } else {
        glColor3f(0.0, 0.0, 0.0);
    }
    rectangle(x-3, y, x+3, y+5);
}

void streetLights() {
    streetLight(-200, -80);
    streetLight(0, -80);
    streetLight(200, -80);
}

void hill()
{
    if(isDay) {
        glColor3f(0.5, 0.87, 1.0);
    } else {
        glColor3f(0.3, 0.4, 0.6);
    }
    circle(70, 120, -250, 90);
    circle(70, 120, -100, 90);
    circle(70, 120, 50, 100);
    circle(70, 120, 200, 90);
}

void soil()
{
    if(isDay) {
        glColor3f(0.75, 0.75, 0.75);
    } else {
        glColor3f(0.4, 0.4, 0.4);
    }
    rectangle(-300, -10, 300, 130);
}

void ground()
{
    if(isDay) {
        glColor3f(0.3, 1.0, 0.53);
    } else {
        glColor3f(0.1, 0.4, 0.2);
    }
    rectangle(-300, -300, 300, -10);
}

void road()
{
    // Road Area
    if(isDay) {
        glColor3f(0.3, 0.3, 0.3);
    } else {
        glColor3f(0.1, 0.1, 0.1);
    }
    rectangle(-300, -250, 300, -80);

    // Road borders
    glColor3f(0.0, 0.0, 0.0);
    rectangle(-300, -80, 300, -83);
    rectangle(-300, -253, 300, -250);

    // Road dividers
    if(isDay) {
        glColor3f(1.0, 1.0, 1.0);
    } else {
        glColor3f(0.6, 0.6, 0.6);
    }
    rectangle(-270, -170, -230, -165);
    rectangle(-270, -170, -200, -165);
    rectangle(-150, -170, 0, -165);
    rectangle(50, -170, 150, -165);
    rectangle(200, -170, 290, -165);
}

void flag()
{
    // Flag stand
    glColor3f(0.5, 0.3, 0.1);
    rectangle(180, -9, 183, 160);

    // Flag
    if(isDay) {
        glColor3f(0.18, 0.72, 0.18);
    } else {
        glColor3f(0.1, 0.5, 0.1);
    }
    rectangle(183, 110, 230, 160);

    // Flag circle
    if(isDay) {
        glColor3f(0.9, 0.0, 0.0);
    } else {
        glColor3f(0.6, 0.0, 0.0);
    }
    circle(12, 18, 207, 135);

    // Top ball
    if(isDay) {
        glColor3f(1.0, 1.0, 0.0);
    } else {
        glColor3f(0.8, 0.8, 0.3);
    }
    circle(3, 5, 182, 163);
}

void tree(int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    if(isDay) {
        glColor3f(0.25, 0.25, 0.25);
    } else {
        glColor3f(0.15, 0.15, 0.15);
    }
    rectangle(a, b, c, d);
    if(isDay) {
        glColor3f(0.0, 0.3, 0.0);
    } else {
        glColor3f(0.0, 0.2, 0.0);
    }
    triangle(e, f, g, h, i);
}

void tree1()
{
    tree(-200, 110, -202, 140, -195, 140, -205, -200, 170);
    tree(-300, 110, -298, 140, -305, 140, -293, -299, 170);
    tree(-270, 110, -268, 140, -275, 140, -263, -269, 170);
    tree(-240, 110, -238, 140, -245, 140, -233, -239, 170);
    tree(-210, 110, -208, 140, -215, 140, -203, -209, 170);
    tree(-180, 110, -178, 140, -185, 140, -173, -179, 170);
    tree(-150, 110, -148, 140, -155, 140, -143, -149, 170);
    tree(-120, 110, -118, 140, -125, 140, -113, -119, 170);
    tree(-90, 110, -88, 140, -95, 140, -83, -89, 170);
    tree(-60, 110, -58, 140, -65, 140, -53, -59, 170);
    tree(-30, 110, -28, 140, -35, 140, -23, -29, 170);
    tree(0, 110, 2, 140, -5, 140, 7, 1, 170);
    tree(30, 110, 32, 140, 25, 140, 37, 31, 170);
    tree(60, 110, 62, 140, 55, 140, 67, 61, 170);
    tree(90, 110, 92, 140, 85, 140, 97, 91, 170);
    tree(120, 110, 122, 140, 115, 140, 127, 121, 170);
    tree(150, 110, 152, 140, 145, 140, 157, 151, 170);
    tree(210, 110, 212, 140, 205, 140, 217, 211, 170);
    tree(240, 110, 242, 140, 235, 140, 247, 241, 170);
    tree(270, 110, 272, 140, 265, 140, 277, 271, 170);
    tree(300, 110, 302, 140, 295, 140, 307, 301, 170);
}

void make_tree2()
{
    if(isDay) {
        glColor3f(0.0, 0.6, 0.0);
    } else {
        glColor3f(0.0, 0.3, 0.0);
    }
    circle(20, 30, 0, 0);
    circle(20, 30, 20, 0);
    circle(20, 30, 40, 0);
    circle(20, 30, 30, 30);
    circle(20, 30, 10, 30);
    circle(20, 30, 10, -30);
    circle(20, 30, 30, -30);

    circle(10, 20, 50, -70);
    circle(10, 20, 60, -60);
    circle(10, 20, 60, -80);

    if(isDay) {
        glColor3f(0.75, 0.5, 0.25);
    } else {
        glColor3f(0.5, 0.3, 0.15);
    }
    rectangle1(10, -130, 30, -130, 10, -30, 30, -30);
    rectangle1(10, -30, 17, -30, 5, 0, 5, 0);
    rectangle1(17, -30, 22, -30, 19, 0, 19, 0);
    rectangle1(22, -30, 30, -30, 35, 0, 35, 0);
    rectangle1(30, -90, 30, -100, 55, -70, 55, -75);
}

void tree2()
{
    glPushMatrix();
    glTranslated(-320, 120, 0);
    make_tree2();
    glPopMatrix();

    glPushMatrix();
    glTranslated(270, 120, 0);
    make_tree2();
    glPopMatrix();

    glPushMatrix();
    glTranslated(100, 120, 0);
    make_tree2();
    glPopMatrix();

    glPushMatrix();
    glTranslated(-200, 120, 0);
    make_tree2();
    glPopMatrix();
}

void drawText(const char* text, float x, float y) {
    if(isDay) {
        glColor3f(0.2, 0.2, 0.2);
    } else {
        glColor3f(0.9, 0.9, 0.9);
    }

    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
}

void drawUniversityBuilding()
{
    // Main building
    if(isDay) {
        glColor3f(0.7, 0.5, 0.5);
    } else {
        glColor3f(0.5, 0.3, 0.3);
    }
    rectangle(-50, -50, 50, 100);

    // Roof
    if(isDay) {
        glColor3f(0.5, 0.3, 0.3);
    } else {
        glColor3f(0.3, 0.2, 0.2);
    }
    rectangle1(-55, 100, 55, 100, -50, 110, 50, 110);

    // Windows
    if(isDay) {
        glColor3f(0.8, 0.8, 1.0);
    } else {
        glColor3f(0.9, 0.9, 0.5);
    }
    for(int i = -40; i <= 40; i += 20) {
        for(int j = -30; j <= 80; j += 20) {
            rectangle(i-5, j-5, i+5, j+5);
        }
    }

    // Door
    glColor3f(0.3, 0.2, 0.1);
    rectangle(-15, -50, 15, -20);
}

void drawLongUniversityBuilding()
{
    // Main building
    if(isDay) {
        glColor3f(0.8, 0.6, 0.6);
    } else {
        glColor3f(0.6, 0.4, 0.4);
    }
    rectangle(-80, -50, 80, 120);

    // Roof
    if(isDay) {
        glColor3f(0.6, 0.4, 0.4);
    } else {
        glColor3f(0.4, 0.3, 0.3);
    }
    rectangle1(-85, 120, 85, 120, -80, 135, 80, 135);

    // Windows
    if(isDay) {
        glColor3f(0.8, 0.8, 1.0);
    } else {
        glColor3f(0.9, 0.9, 0.5);
    }
    for(int i = -70; i <= 70; i += 20) {
        for(int j = -30; j <= 100; j += 20) {
            rectangle(i-5, j-5, i+5, j+5);
        }
    }

    // Doors
    glColor3f(0.3, 0.2, 0.1);
    rectangle(-25, -50, -10, -20);
    rectangle(10, -50, 25, -20);

    // Architectural details
    if(isDay) {
        glColor3f(0.9, 0.7, 0.7);
    } else {
        glColor3f(0.7, 0.5, 0.5);
    }
    rectangle(-85, 80, -80, 120);
    rectangle(80, 80, 85, 120);

    // Signboard
    if(isDay) {
        glColor3f(0.9, 0.9, 0.7);
    } else {
        glColor3f(0.7, 0.7, 0.5);
    }
    rectangle(-60, 140, 60, 160);

    // Signboard border
    glColor3f(0.3, 0.2, 0.1);
    rectangle(-60, 140, -59, 160);
    rectangle(59, 140, 60, 160);
    rectangle(-60, 140, 60, 141);
    rectangle(-60, 159, 60, 160);

    // University name
    drawText("R.P. Shaha University", -30, 148);
}

void universityBuildings()
{
    glPushMatrix();
    glTranslatef(-250, 0, 0);
    drawUniversityBuilding();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-50, 0, 0);
    drawLongUniversityBuilding();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(100, 0, 0);
    drawUniversityBuilding();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(50, -20, 0);
    glScalef(0.9, 0.9, 1.0);
    drawUniversityBuilding();
    glPopMatrix();
}

void busmake()
{
    // Main bus body
    if(isDay) {
        glColor3f(1.0, 0.9, 0.0);
    } else {
        glColor3f(0.7, 0.6, 0.0);
    }
    rectangle(-100, -25, 10, 65);

    // Front part
    if(isDay) {
        glColor3f(1.0, 0.85, 0.0);
    } else {
        glColor3f(0.6, 0.5, 0.0);
    }
    rectangle(-100, -25, -95, 65);

    // Windows
    if(isDay) {
        glColor3f(0.7, 0.9, 1.0);
    } else {
        glColor3f(0.3, 0.4, 0.5);
    }
    rectangle(-95, 35, -85, 60);
    rectangle(-80, 35, -65, 60);
    rectangle(-60, 35, -45, 60);
    rectangle(-40, 35, -25, 60);
    rectangle(-20, 35, -5, 60);
    rectangle(0, 35, 15, 60);

    // Headlights
    if(isDay) {
        glColor3f(1.0, 1.0, 0.7);
    } else {
        glColor3f(1.0, 1.0, 0.9);
    }
    rectangle(5, -15, 8, -5);
    rectangle(-102, -15, -99, -5);

    // Wheels
    glColor3f(0, 0, 0);
    circle(10, 8, -75, -25);
    circle(10, 8, -15, -25);

    // Wheel centers
    glColor3f(1, 1, 1);
    circle(6, 5, -75, -25);
    circle(6, 5, -15, -25);

    // Bus lines
    if(isDay) {
        glColor3f(0.8, 0.6, 0.0);
    } else {
        glColor3f(0.5, 0.4, 0.0);
    }
    rectangle(-95, 30, 10, 32);
    rectangle(-95, 58, 10, 60);

    // Door
    glColor3f(0.3, 0.2, 0.1);
    rectangle(-50, -25, -40, 20);

    // Door handle
    glColor3f(0.7, 0.7, 0.7);
    rectangle(-48, 0, -46, 5);
}

void busMove()
{
    bm = bm - 0.4;
    if (bm < -350)
        bm = 350;
    glutPostRedisplay();
}

void bus()
{
    glPushMatrix();
    glTranslatef(bm, -215, 0);
    glScalef(1.2, 1.2, 1.0);
    busmake();
    glPopMatrix();
}

void myDisplay()
{
    if(isDay) {
        glClearColor(0.3, 0.65, 1.0, 1.0);
    } else {
        glClearColor(0.05, 0.05, 0.2, 1.0);
    }
    glClear(GL_COLOR_BUFFER_BIT);

    stars();
    sun();
    cloud();
    hill();
    soil();
    ground();
    road();
    tree1();
    tree2();
    flag();
    universityBuildings();
    streetLights();
    bus();
    glFlush();
}

void init()
{
    glClearColor(0.3, .65, 1, 1.0);
    glOrtho(-300, 300, -300, 300, -150, 500);
}

void my_keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 's':
    case 'S':
        // Toggle bus movement
        if (busMoving) {
            glutIdleFunc(NULL);
            busMoving = 0;
        } else {
            glutIdleFunc(busMove);
            busMoving = 1;
        }
        break;
    case 'd': // Day mode
    case 'D':
        isDay = 1;
        glutPostRedisplay();
        break;
    case 'n': // Night mode
    case 'N':
        isDay = 0;
        glutPostRedisplay();
        break;

    default:
        break;
    }
}

void spe_key(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_UP:
        ty += 5;
        glutPostRedisplay();
        break;

    case GLUT_KEY_DOWN:
        ty -= 5;
        glutPostRedisplay();
        break;

    case GLUT_KEY_RIGHT:
        tx += 5;
        glutPostRedisplay();
        break;
    case GLUT_KEY_LEFT:
        tx -= 5;
        glutPostRedisplay();
        break;

    default:
        break;
    }
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1500, 700);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Campus View");
    init();
    glutDisplayFunc(myDisplay);
    glutSpecialFunc(spe_key);
    glutKeyboardFunc(my_keyboard);
    glutMainLoop();
    return 0;
}
