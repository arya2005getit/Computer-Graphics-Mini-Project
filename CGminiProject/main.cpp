#include <GL/freeglut.h>
#include <cmath>
#include <iostream>
using namespace std;

const double PI = 3.14159265358979323846;

int gridArr[3][3] = { {0,0,0},{0,0,0},{0,0,0} }; // 0-empty,1-X,2-O
int turn = 1;            // 1 -> X, 2 -> O
int winner = 0;          // 0 none, 1 X, 2 O, -1 draw

void putPixel(int x,int y){
    glBegin(GL_POINTS);
    glVertex2i(x,y);
    glEnd();
}

// Bresenham integer line
void lineB(int x0,int y0,int x1,int y1){
    int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
    int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
    int err = dx + dy;
    while (true) {
        putPixel(x0,y0);
        if (x0==x1 && y0==y1) break;
        int e2 = 2*err;
        if (e2 >= dy) { err += dy; x0 += sx; }
        if (e2 <= dx) { err += dx; y0 += sy; }
    }
}

// Draw X or O in cell (r,c)
// Grid origin at 100, size 600 (cells 200x200). Centers at 200,400,600
void drawXO(int r,int c){
    int cx = 200 + c*200; // center x
    int cy = 200 + r*200; // center y
    if (gridArr[r][c] == 1) { // X
        glColor3f(0.8f,0.1f,0.1f);
        lineB(cx-60, cy-60, cx+60, cy+60);
        lineB(cx-60, cy+60, cx+60, cy-60);
    } else if (gridArr[r][c] == 2) { // O
        glColor3f(0.1f,0.1f,0.8f);
        int R = 60;
        for (int a=0;a<360;a++){
            double rad = a * PI / 180.0;
            int x = cx + (int)round(R * cos(rad));
            int y = cy + (int)round(R * sin(rad));
            putPixel(x,y);
        }
    }
}

// draw grid lines (interior only)
void drawGrid(){
    glColor3f(0.0f,0.0f,0.0f);
    // horizontals
    lineB(100, 300, 700, 300);
    lineB(100, 500, 700, 500);
    // verticals
    lineB(300, 100, 300, 700);
    lineB(500, 100, 500, 700);
}

// check winner (returns 0/1/2 or -1 for draw)
int checkWinner(){
    // rows
    for (int r=0;r<3;r++){
        if (gridArr[r][0] && gridArr[r][0]==gridArr[r][1] && gridArr[r][1]==gridArr[r][2]) return gridArr[r][0];
    }
    // cols
    for (int c=0;c<3;c++){
        if (gridArr[0][c] && gridArr[0][c]==gridArr[1][c] && gridArr[1][c]==gridArr[2][c]) return gridArr[0][c];
    }
    // diags
    if (gridArr[0][0] && gridArr[0][0]==gridArr[1][1] && gridArr[1][1]==gridArr[2][2]) return gridArr[0][0];
    if (gridArr[0][2] && gridArr[0][2]==gridArr[1][1] && gridArr[1][1]==gridArr[2][0]) return gridArr[0][2];
    // draw?
    bool full=true;
    for (int r=0;r<3;r++) for (int c=0;c<3;c++) if (gridArr[r][c]==0) full=false;
    if (full) return -1;
    return 0;
}

void display(){
    glClearColor(1,1,1,1);
    glClear(GL_COLOR_BUFFER_BIT);

    drawGrid();

    // draw existing marks
    for (int r=0;r<3;r++) for (int c=0;c<3;c++) if (gridArr[r][c]) drawXO(r,c);

    glFlush();
}

// handle clicks; GLUT y origin is top with our ortho (we set that)
void mouse(int button,int state,int x,int y){
    if (button!=GLUT_LEFT_BUTTON || state!=GLUT_DOWN) return;
    if (winner) return; // game over
    // grid bounds 100..700
    if (x < 100 || x >= 700 || y < 100 || y >= 700) return;
    int col = (x - 100) / 200;
    int row = (y - 100) / 200;
    if (row<0||row>2||col<0||col>2) return;
    if (gridArr[row][col] == 0) {
        gridArr[row][col] = turn;
        winner = checkWinner();
        if (winner == 1) cout << "X Wins!\n";
        else if (winner == 2) cout << "O Wins!\n";
        else if (winner == -1) cout << "Draw!\n";
        turn = 3 - turn;
        glutPostRedisplay();
    }
}

// keyboard: R to reset, ESC to quit
void keyboard(unsigned char key,int,int){
    if (key==27) exit(0);
    if (key=='r' || key=='R') {
        for (int r=0;r<3;r++) for (int c=0;c<3;c++) gridArr[r][c]=0;
        turn = 1; winner = 0;
        cout<<"Reset\n";
        glutPostRedisplay();
    }
}

void init(){
    glPointSize(2.0f);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    // origin top-left: left=0 right=800 top=0 bottom=800 -> use (0,800,800,0)
    gluOrtho2D(0,800,800,0);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
}

int main(int argc,char** argv){
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_SINGLE|GLUT_RGB);
    glutInitWindowSize(800,800);
    glutCreateWindow("Simple TicTacToe (fixed)");
    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    cout<<"Click to play. R=reset, ESC=quit\n";
    glutMainLoop();
    return 0;
}
