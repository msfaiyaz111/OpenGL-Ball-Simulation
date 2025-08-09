#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <GL/glut.h>

#define pi (2 * acos(0.0))

int drawgrid;
int drawaxes;
double angle;

// Camera
double posX = 100, posY = 100, posZ = 50;
double lX = -1, lY = -1, lZ = 0;
double rX = -1, rY = 1, rZ = 0;
double uX = 0, uY = 0, uZ = 1;

struct point
{
    double x, y, z;
};
struct point ballPos, ballVel;
double ballRadius = 5;
double restitution = 0.75;
double gravity = 9.8;
bool simulate = false;
bool showVelocity = true;
double initialSpeed = 50;

void drawAxes()
{
    if (drawaxes == 1)
    {
        glColor3f(1.0, 1.0, 1.0);
        glBegin(GL_LINES);
        {
            glVertex3f(100, 0, 0);
            glVertex3f(-100, 0, 0);

            glVertex3f(0, -100, 0);
            glVertex3f(0, 100, 0);

            glVertex3f(0, 0, 100);
            glVertex3f(0, 0, -100);
        }
        glEnd();
    }
}

void drawGrid()
{
    int i;
    if (drawgrid == 1)
    {
        glColor3f(0.6, 0.6, 0.6); // grey
        glBegin(GL_LINES);
        {
            for (i = -8; i <= 8; i++)
            {
                if (i == 0)
                    continue;
                glVertex3f(i * 10, -90, 0);
                glVertex3f(i * 10, 90, 0);
                glVertex3f(-90, i * 10, 0);
                glVertex3f(90, i * 10, 0);
            }
        }
        glEnd();
    }
}

void drawSquare(double a)
{
    glBegin(GL_QUADS);
    {
        glVertex3f(a, a, 2);
        glVertex3f(a, -a, 2);
        glVertex3f(-a, -a, 2);
        glVertex3f(-a, a, 2);
    }
    glEnd();
}

void drawSS()
{
    glColor3f(1, 0, 0);
    drawSquare(20);

    glRotatef(angle, 0, 0, 1);
    glTranslatef(110, 0, 0);
    glRotatef(2 * angle, 0, 0, 1);
    glColor3f(0, 1, 0);
    drawSquare(15);

    glPushMatrix();
    {
        glRotatef(angle, 0, 0, 1);
        glTranslatef(60, 0, 0);
        glRotatef(2 * angle, 0, 0, 1);
        glColor3f(0, 0, 1);
        drawSquare(10);
    }
    glPopMatrix();

    glRotatef(3 * angle, 0, 0, 1);
    glTranslatef(40, 0, 0);
    glRotatef(4 * angle, 0, 0, 1);
    glColor3f(1, 1, 0);
    drawSquare(5);
}

void keyboardListener(unsigned char key, int x, int y)
{
    double rate = 3.0;
    switch (key)
    {

    case '1': // yaw left
    {
        double angle = 0.03;
        double cosA = cos(angle), sinA = sin(angle);
        double tempLX = lX * cosA - rX * sinA;
        double tempLY = lY * cosA - rY * sinA;
        double tempRX = lX * sinA + rX * cosA;
        double tempRY = lY * sinA + rY * cosA;
        lX = tempLX;
        lY = tempLY;
        rX = tempRX;
        rY = tempRY;
    }
    break;
    case '2': // yaw right
    {
        double angle = -0.03;
        double cosA = cos(angle), sinA = sin(angle);
        double tempLX = lX * cosA - rX * sinA;
        double tempLY = lY * cosA - rY * sinA;
        double tempRX = lX * sinA + rX * cosA;
        double tempRY = lY * sinA + rY * cosA;
        lX = tempLX;
        lY = tempLY;
        rX = tempRX;
        rY = tempRY;
    }
    break;
    case '3': // pitch up
    {
        double angle = 0.03;
        double cosA = cos(angle), sinA = sin(angle);
        double tempLX = lX * cosA + uX * sinA;
        double tempLY = lY * cosA + uY * sinA;
        double tempLZ = lZ * cosA + uZ * sinA;
        double tempUX = -lX * sinA + uX * cosA;
        double tempUY = -lY * sinA + uY * cosA;
        double tempUZ = -lZ * sinA + uZ * cosA;
        lX = tempLX;
        lY = tempLY;
        lZ = tempLZ;
        uX = tempUX;
        uY = tempUY;
        uZ = tempUZ;
    }
    break;
    case '4': // pitch down
    {
        double angle = -0.03;
        double cosA = cos(angle), sinA = sin(angle);
        double tempLX = lX * cosA + uX * sinA;
        double tempLY = lY * cosA + uY * sinA;
        double tempLZ = lZ * cosA + uZ * sinA;
        double tempUX = -lX * sinA + uX * cosA;
        double tempUY = -lY * sinA + uY * cosA;
        double tempUZ = -lZ * sinA + uZ * cosA;
        lX = tempLX;
        lY = tempLY;
        lZ = tempLZ;
        uX = tempUX;
        uY = tempUY;
        uZ = tempUZ;
    }
    break;
    case '5': // roll clockwise
    {
        double angle = -0.03;
        double cosA = cos(angle), sinA = sin(angle);
        double tempRX = rX * cosA + uX * sinA;
        double tempRY = rY * cosA + uY * sinA;
        double tempRZ = rZ * cosA + uZ * sinA;
        double tempUX = -rX * sinA + uX * cosA;
        double tempUY = -rY * sinA + uY * cosA;
        double tempUZ = -rZ * sinA + uZ * cosA;
        rX = tempRX;
        rY = tempRY;
        rZ = tempRZ;
        uX = tempUX;
        uY = tempUY;
        uZ = tempUZ;
    }
    break;
    case '6': // roll counterclockwise
    {
        double angle = 0.03;
        double cosA = cos(angle), sinA = sin(angle);
        double tempRX = rX * cosA + uX * sinA;
        double tempRY = rY * cosA + uY * sinA;
        double tempRZ = rZ * cosA + uZ * sinA;
        double tempUX = -rX * sinA + uX * cosA;
        double tempUY = -rY * sinA + uY * cosA;
        double tempUZ = -rZ * sinA + uZ * cosA;
        rX = tempRX;
        rY = tempRY;
        rZ = tempRZ;
        uX = tempUX;
        uY = tempUY;
        uZ = tempUZ;
    }
    break;
    case 'w': // move upward without changing reference
        posX += uX * rate;
        posY += uY * rate;
        posZ += uZ * rate;
        break;
    case 's': // move downward without changing reference
        posX -= uX * rate;
        posY -= uY * rate;
        posZ -= uZ * rate;
        break;
    case ' ':
        simulate = !simulate;
        break;
    case 'r':
        ballPos = {(double)(rand()%100), (double)(rand()%100), (double)(rand()%100)};
        ballVel = {(double)(rand() % 100), (double)(rand() % 100), (double)(rand() % 100)};
        simulate = false;
        break;
    case '+':
        initialSpeed += 5;
        break;
    case '-':
        if (initialSpeed > 5)
            initialSpeed -= 5;
        break;
    case 'v':
        showVelocity = !showVelocity;
        break;

    default:
        break;
    }
}

void specialKeyListener(int key, int x, int y)
{
    double rate = 3.0;
    switch (key)
    {
    case GLUT_KEY_UP:
        posX += lX * rate;
        posY += lY * rate;
        posZ += lZ * rate;
        break;
    case GLUT_KEY_DOWN:
        posX -= lX * rate;
        posY -= lY * rate;
        posZ -= lZ * rate;
        break;
    case GLUT_KEY_RIGHT:
        posX += rX * rate;
        posY += rY * rate;
        posZ += rZ * rate;
        break;
    case GLUT_KEY_LEFT:
        posX -= rX * rate;
        posY -= rY * rate;
        posZ -= rZ * rate;
        break;
    case GLUT_KEY_PAGE_UP:
        posX += uX * rate;
        posY += uY * rate;
        posZ += uZ * rate;
        break;
    case GLUT_KEY_PAGE_DOWN:
        posX -= uX * rate;
        posY -= uY * rate;
        posZ -= uZ * rate;
        break;
    default:
        break;
    }
}

void mouseListener(int button, int state, int x, int y)
{
    switch (button)
    {
    case GLUT_LEFT_BUTTON:
        if (state == GLUT_DOWN)
        {
            drawaxes = 1 - drawaxes;
        }
        break;
    default:
        break;
    }
}
void drawSphere(double radius, int slices, int stacks)
{
    struct point points[100][100];
    int i, j;
    double h, r;

    for (i = 0; i <= stacks; i++)
    {
        h = radius * sin(((double)i / stacks) * (pi / 2));
        r = radius * cos(((double)i / stacks) * (pi / 2));
        for (j = 0; j <= slices; j++)
        {
            points[i][j].x = r * cos(((double)j / slices) * 2 * pi);
            points[i][j].y = r * sin(((double)j / slices) * 2 * pi);
            points[i][j].z = h;
        }
    }

    for (i = 0; i < stacks; i++)
    {
        glBegin(GL_QUADS);
        {
            for (j = 0; j < slices; j++)
            {
                glVertex3f(points[i][j].x, points[i][j].y, points[i][j].z);
                glVertex3f(points[i][j + 1].x, points[i][j + 1].y, points[i][j].z);
                glVertex3f(points[i + 1][j + 1].x, points[i + 1][j + 1].y, points[i + 1][j].z);
                glVertex3f(points[i + 1][j].x, points[i + 1][j].y, points[i + 1][j].z);
            }
        }
        glEnd();
    }
}

void drawCube()
{
    double size = 100;
    // Floor 
    int i, j;
    int cells = 20;
    double cellSize = (2 * size) / cells;

    for (i = -cells / 2; i < cells / 2; i++)
    {
        for (j = -cells / 2; j < cells / 2; j++)
        {
            if ((i + j) % 2 == 0)
                glColor3f(1, 1, 1); // white
            else
                glColor3f(0, 0, 0); // black

            glBegin(GL_QUADS);
            {
                glVertex3f(i * cellSize, j * cellSize, 0);
                glVertex3f((i + 1) * cellSize, j * cellSize, 0);
                glVertex3f((i + 1) * cellSize, (j + 1) * cellSize, 0);
                glVertex3f(i * cellSize, (j + 1) * cellSize, 0);
            }
            glEnd();
        }
    }

    // Walls and ceiling
    glColor3f(1, 0, 0); // red wall (X = +size)
    glBegin(GL_QUADS);
    {
        glVertex3f(size, size, 0);
        glVertex3f(size, -size, 0);
        glVertex3f(size, -size, 2 * size);
        glVertex3f(size, size, 2 * size);
    }
    glEnd();

    glColor3f(0, 1, 0); // green wall (Y = +size)
    glBegin(GL_QUADS);
    {
        glVertex3f(size, size, 0);
        glVertex3f(-size, size, 0);
        glVertex3f(-size, size, 2 * size);
        glVertex3f(size, size, 2 * size);
    }
    glEnd();

    glColor3f(0, 0, 1); // blue wall (X = -size)
    glBegin(GL_QUADS);
    {
        glVertex3f(-size, -size, 0);
        glVertex3f(-size, size, 0);
        glVertex3f(-size, size, 2 * size);
        glVertex3f(-size, -size, 2 * size);
    }
    glEnd();

    glColor3f(1, 1, 0); // yellow wall (Y = -size)
    glBegin(GL_QUADS);
    {
        glVertex3f(size, -size, 0);
        glVertex3f(-size, -size, 0);
        glVertex3f(-size, -size, 2 * size);
        glVertex3f(size, -size, 2 * size);
    }
    glEnd();

    glColor3f(0, 1, 1); // cyan ceiling
    glBegin(GL_QUADS);
    {
        glVertex3f(size, size, 2 * size);
        glVertex3f(-size, size, 2 * size);
        glVertex3f(-size, -size, 2 * size);
        glVertex3f(size, -size, 2 * size);
    }
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glClearColor(0, 0, 0, 0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(posX, posY, posZ, posX + lX, posY + lY, posZ + lZ, uX, uY, uZ);

    glMatrixMode(GL_MODELVIEW);

    drawAxes();
    drawGrid();
    drawCube();

    // Draw Ball
    glPushMatrix();
    {
        glTranslatef(ballPos.x, ballPos.y, ballPos.z);
        glColor3f(1.0, 0.4, 0.7);
        glutSolidSphere(ballRadius, 20, 20);
    }
    glPopMatrix();

    // Draw velocity vector
    if (showVelocity)
    {
        glLineWidth(3.0);
        glColor3f(1, 0, 0);
        glBegin(GL_LINES);
        {
            glVertex3f(ballPos.x, ballPos.y, ballPos.z);
            glVertex3f(ballPos.x + ballVel.x * 2, ballPos.y + ballVel.y * 2, ballPos.z + ballVel.z * 2);
        }
        glEnd();
    }

    glutSwapBuffers();
}

void animate()
{
    if (simulate)
    {
        double dt = 0.05; // time step

        // Update velocity
        ballVel.z -= gravity * dt;

        // Update position
        ballPos.x += ballVel.x * dt;
        ballPos.y += ballVel.y * dt;
        ballPos.z += ballVel.z * dt;

        double bound = 100 - ballRadius;

        // Collisions with walls
        if (ballPos.x > bound || ballPos.x < -bound)
        {
            ballVel.x = -ballVel.x * restitution;
            ballPos.x = (ballPos.x > bound) ? bound : -bound;
            if (fabs(ballVel.x) < 2.0) // come to rest
                ballVel.x = 0;
            // if(ballVel.z == 0){
            //     ballVel.x = ballVel.x *0.9;
            // }
        }
        if (ballPos.y > bound || ballPos.y < -bound)
        {
            ballVel.y = -ballVel.y * restitution;
            ballPos.y = (ballPos.y > bound) ? bound : -bound;
            if (fabs(ballVel.y) < 2.0) // come to rest
                ballVel.y = 0;
            // if (ballVel.z == 0)
            // {
            //     ballVel.y = ballVel.y * 0.9;
            // }
        }
        if (ballPos.z > 2 * bound) // ceiling
        {
            ballVel.z = -ballVel.z * restitution;
            ballPos.z = 2 * bound;
        }
        if (ballPos.z < ballRadius) // floor
        {
            ballVel.z = -ballVel.z * restitution;
            ballPos.z = ballRadius;
            if (fabs(ballVel.z) < 2.0) // come to rest
                ballVel.z = 0;
        }
    }

    angle += 0.05;
    glutPostRedisplay();
}

void init()
{
    drawgrid = 1;
    drawaxes = 1;
    angle = 0;
    glClearColor(0, 0, 0, 0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(80, 1, 1, 10000.0);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitWindowSize(800, 800);
    glutInitWindowPosition(0, 0);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGB);

    glutCreateWindow("Free Camera Control");

    init();

    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutIdleFunc(animate);

    glutKeyboardFunc(keyboardListener);
    glutSpecialFunc(specialKeyListener);
    glutMouseFunc(mouseListener);

    glutMainLoop();

    return 0;
}
