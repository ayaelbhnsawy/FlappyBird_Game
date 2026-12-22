#include <GL/glut.h>
#include <cstdio>
#include "Background.cpp"
#include "Bird.cpp"
#include "Columns.cpp"
#include "Messages.cpp"
#include "Sound.h"


bool showStart = true;       
bool gameOver = false; 
bool soundStarted = false;
float gameTime = 0.0f;     
float speedMultiplier = 1.0f;
float baseSpeed = 2.0f;
float GROUND_HEIGHT = 70.0f;
int score = 0;      


// Objects
Background bg;
Bird bird;
Columns cols;
Messages msg;

// Increase Score
void updateScore() {
    for (auto& col : cols.columns) {
        if (!col.passed && bird.PosBird_x > col.x + col.width) {
            col.passed = true;
            score++;
        }
    }
}

// Check Bird Collision collide any column
void checkCollision() {
    for (auto& col : cols.columns) {
        if ((bird.PosBird_x + bird.radius > col.x && bird.PosBird_x - bird.radius < col.x + col.width &&
            (bird.PosBird_y + bird.radius > col.topHeight || bird.PosBird_y - bird.radius < col.bottomHeight))
            || bird.PosBird_y - bird.radius <= GROUND_HEIGHT) {

            gameOver = true;
            PlaySound(NULL, 0, 0); 
            playGameOver();
            msg.finalScore = score;
            break; 
        }
    }
}



// Update All Game
void update(int value) {
    if (!showStart && !gameOver) {
        gameTime += 0.016f;
        speedMultiplier = 1.0f + gameTime * 0.02f;
        float speed = baseSpeed * speedMultiplier;

        cols.updateColumns(speed);
        bird.updateBird();
        checkCollision();
        updateScore();
    }
    glutPostRedisplay();
    glutTimerFunc(1000 / 60, update, 0);
}

 // Draw & Display Current Score
void drawScore() {
    glColor3f(1, 1, 1);
    std::string scoreStr = "Score: " + std::to_string(score);
    glRasterPos2f(10, 570);
    for (char c : scoreStr) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    bg.drawBackground();
    bg.drawGrass();
    bg.drawTree();
    bg.drawCloud();
    cols.drawColumns();
    bird.drawBird();

    if (!showStart && !gameOver) {
        drawScore(); 
    }

    // Message
    if (showStart) {
        msg.showStart = true;
        msg.gameOver = false;
        msg.displayMessage(400, 300);
    }
    else if (gameOver) {
        msg.showStart = false;
        msg.gameOver = true;
        msg.displayMessage(400, 300);
    }

    glFlush();
}
// Click Mouse 
void mouse(int button, int state, int mx, int my) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int mouseY = 600 - my;

        if (showStart && mx >= 300 && mx <= 500 && mouseY >= 230 && mouseY <= 283) {
            showStart = false;
            bird.jump();
        }
        if (gameOver && mx >= 350 && mx <= 550 && mouseY >= 220 && mouseY <= 265) {
            gameOver = false;
            showStart = false;
            score = 0;
            bird.PosBird_y = 300;
            bird.velocity = 0;
            cols.columns.clear();
            cols.initColumns();
            playBackground();
            soundStarted = true;
    }
 }
}

// Click Keyboard
void keyboard(unsigned char key, int x, int y) {
    if (showStart && key == ' ') {
        showStart = false;
        bird.jump();
        if (!soundStarted) {
            playBackground();
            soundStarted = true;
        }
    }


    if (!gameOver && !showStart && key == ' ') {
        bird.jump();
    }
    if (gameOver && (key == 'r' || key == 'R')) {
            gameOver = false;
            showStart = false;
            score = 0;
            bird.PosBird_y = 300;
            bird.velocity = 0;
            cols.columns.clear();
            cols.initColumns();
            playBackground();
            soundStarted = true;
        }

    }


void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 800, 0, 600);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA | GLUT_ALPHA);
    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Floppy Bird");
    cols.initColumns();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc([](int b, int s, int x, int y) { mouse(b, s, x, y); glutPostRedisplay(); });
    glutReshapeFunc(reshape);
    glutTimerFunc(1000 / 60, update, 0);
    glutMainLoop();
    return 0;
}
