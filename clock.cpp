#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<ctime>
#include<iostream>
using namespace std;

#include <GL/glut.h>

#define pi (2*acos(0.0))

double cameraHeight;
double cameraAngle;
int drawgrid;
int drawaxes;
double angle;

struct point
{
	double x,y,z;
};
struct clockPoint
{
	double x,y;
};
struct clockPoint points[60];
struct minutePoint
{
	double x,y;
};
struct minutePoint minutePoints[60];

struct hourPoint
{
	double x,y;
};
struct hourPoint hourPoints[12];






void keyboardListener(unsigned char key, int x,int y){
	switch(key){

		case '1':
			drawgrid=1-drawgrid;
			break;

		default:
			break;
	}
}


void specialKeyListener(int key, int x,int y){
	switch(key){
		case GLUT_KEY_DOWN:		//down arrow key
			cameraHeight -= 3.0;
			break;
		case GLUT_KEY_UP:		// up arrow key
			cameraHeight += 3.0;
			break;

		case GLUT_KEY_RIGHT:
			cameraAngle += 0.03;
			break;
		case GLUT_KEY_LEFT:
			cameraAngle -= 0.03;
			break;

		case GLUT_KEY_PAGE_UP:
			break;
		case GLUT_KEY_PAGE_DOWN:
			break;

		case GLUT_KEY_INSERT:
			break;

		case GLUT_KEY_HOME:
			break;
		case GLUT_KEY_END:
			break;

		default:
			break;
	}
}


void mouseListener(int button, int state, int x, int y){	//x, y is the x-y of the screen (2D)
	switch(button){
		case GLUT_LEFT_BUTTON:
			if(state == GLUT_DOWN){		// 2 times?? in ONE click? -- solution is checking DOWN or UP
				drawaxes=1-drawaxes;
			}
			break;

		case GLUT_RIGHT_BUTTON:
			//........
			break;

		case GLUT_MIDDLE_BUTTON:
			//........
			break;

		default:
			break;
	}
}

void drawClockface()
{
	glColor3f(1,1,1);
	int i;
	double radius = 100;
	int segments = 100000;

	glBegin(GL_LINE_LOOP);
	{
		for(i=0;i<=segments;i++)
		{
			glVertex3f(radius*cos((90 - ((double)i * 360/segments)) * pi / 180), radius*sin((90 - ((double)i * 360/segments)) * pi / 180), 0);
		}
	}
	glEnd();
	for(i=0;i<60;i=i+5)
	{
		glLineWidth(3.0);
		glBegin(GL_LINES);
		{
			glVertex3f(points[i].x, points[i].y, 0);
			glVertex3f(points[i].x * 0.9, points[i].y * 0.9, 0);
		}
		glEnd();
	}
	for (i = 0; i < 60; i++)
	{
		glLineWidth(2.0);
		glBegin(GL_LINES);
		{
			glVertex3f(points[i].x, points[i].y, 0);
			glVertex3f(points[i].x * 0.95, points[i].y * 0.95, 0);
		}
		glEnd();
	}
}
void generateSecondPoints()
{
	int i;
	double radius = 100;
	int segments = 60;
	for(i=0;i<=segments;i++)
	{
		points[i].x = radius * cos((90 - ((double)i * 6)) * pi / 180);
		points[i].y = radius * sin((90 - ((double)i * 6)) * pi / 180);
	}
}

void generateMinutePoints()
{
	int i;
	double radius = 60;
	int segments = 60;
	for (i = 0; i <= segments; i++)
	{
		minutePoints[i].x = radius * cos((90 - ((double)i * 6)) * pi / 180);
		minutePoints[i].y = radius * sin((90 - ((double)i * 6)) * pi / 180);
	}
}

void generateHourPoints()
{
	int i;
	double radius = 50;
	int segments = 12;
	for (i = 0; i <= segments; i++)
	{
		hourPoints[i].x = radius * cos((90 - ((double)i * 30)) * pi / 180);
		hourPoints[i].y = radius * sin((90 - ((double)i * 30)) * pi / 180);
	}
}

void drawSecondHand(std::time_t t)
{
	int seconds = std::localtime(&t)->tm_sec;
	glLineWidth(1.0);
	glColor3f(1,0,0); //red color for second hand
	glBegin(GL_LINES);
	{
		glVertex3f(0, 0, 0);
		glVertex3f(points[seconds].x, points[seconds].y, 0);
	}
	glEnd();
}

void drawMinuteHand(std::time_t t)
{
	int minutes = std::localtime(&t)->tm_min;
	glLineWidth(2.0);
	glColor3f(0,1,0); //green color for minute hand
	glBegin(GL_LINES);
	{
		glVertex3f(0, 0, 0);
		glVertex3f(minutePoints[minutes].x, minutePoints[minutes].y, 0);
	}
	glEnd();
}

void drawHourHand(std::time_t t)
{
	int hours = std::localtime(&t)->tm_hour % 12;
	glLineWidth(5.0);
	glColor3f(0,0,1); //blue color for hour hand
	glBegin(GL_LINES);
	{
		glVertex3f(0, 0, 0);
		glVertex3f(hourPoints[hours].x, hourPoints[hours].y, 0);
	}
	glEnd();
}

void display(){

	//clear the display
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glClearColor(0,0,0,0);	//color black
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	/********************
	/ set-up camera here
	********************/
	//load the correct matrix -- MODEL-VIEW matrix
	glMatrixMode(GL_MODELVIEW);

	//initialize the matrix
	glLoadIdentity();

	//now give three info
	//1. where is the camera (viewer)?
	//2. where is the camera looking?
	//3. Which direction is the camera's UP direction?

	//gluLookAt(100,100,100,	0,0,0,	0,0,1);
	//gluLookAt(200*cos(cameraAngle), 200*sin(cameraAngle), cameraHeight,		0,0,0,		0,0,1);
	gluLookAt(0,0,200,	0,0,0,	0,1,0);


	//again select MODEL-VIEW
	glMatrixMode(GL_MODELVIEW);


	/****************************
	/ Add your objects from here
	****************************/
	//add objects
	drawClockface();

	std::time_t t = time(nullptr);
	// std::cout << "Current time: " << std::ctime(&t);
	generateSecondPoints();
	generateMinutePoints();
	generateHourPoints();
	// for(int i=0;i<60;i++){
	// 	cout << "Point " << i << ": (" << points[i].x << ", " << points[i].y << ")" << endl;
	// }
	drawSecondHand(t);
	drawMinuteHand(t);
	drawHourHand(t);
	
	//drawAxes();
	//drawGrid();

    //glColor3f(1,0,0);
    //drawSquare(10);

    //drawSS();

    //drawCircle(30,24);

    //drawCone(20,50,24);

	//drawSphere(30,24,20);




	//ADD this line in the end --- if you use double buffer (i.e. GL_DOUBLE)
	glutSwapBuffers();
}


void animate(){
	angle+=0.05;
	//codes for any changes in Models, Camera
	glutPostRedisplay();
}

void init(){
	//codes for initialization
	drawgrid=0;
	drawaxes=1;
	cameraHeight=150.0;
	cameraAngle=1.0;
	angle=0;

	//clear the screen
	glClearColor(0,0,0,0);

	/************************
	/ set-up projection here
	************************/
	//load the PROJECTION matrix
	glMatrixMode(GL_PROJECTION);

	//initialize the matrix
	glLoadIdentity();

	//give PERSPECTIVE parameters
	gluPerspective(80,	1,	1,	1000.0);
	//field of view in the Y (vertically)
	//aspect ratio that determines the field of view in the X direction (horizontally)
	//near distance
	//far distance
}

int main(int argc, char **argv){
	glutInit(&argc,argv);
	glutInitWindowSize(500, 500);
	glutInitWindowPosition(0, 0);
	glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGB);	//Depth, Double buffer, RGB color

	glutCreateWindow("Clock");

	init();

	glEnable(GL_DEPTH_TEST);	//enable Depth Testing

	glutDisplayFunc(display);	//display callback function
	glutIdleFunc(animate);		//what you want to do in the idle time (when no drawing is occuring)

	glutKeyboardFunc(keyboardListener);
	glutSpecialFunc(specialKeyListener);
	glutMouseFunc(mouseListener);

	glutMainLoop();		//The main loop of OpenGL

	return 0;
}
