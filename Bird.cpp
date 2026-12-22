#include <GL/glut.h>
#include <cmath>

const float PI = 3.14159f;
extern bool gameOver;  

class Bird {
public:
    float PosBird_x = 150.0f;
    float PosBird_y = 300.0f;
    float radius = 20.0f;
    float velocity = 0.0f;
    float gravity = -0.5f;
    float jumpForce = 8.0f;

    // Draw Circle to use Bird 
    void drawCircle(float cx, float cy, float r, int segments = 36) {
        glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segments; ++i) {
            float angle = 2.0f * PI * i / segments;
            glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
        }
        glEnd();
    }

    // Draw bird (body, eye, beak, wing)
    void drawBird() {
        // Body
        glColor4f(1.0f, 0.620f, 0.259f, 1.0f);
        drawCircle(PosBird_x, PosBird_y, radius);

        // Eye
        glColor3f(1.0f, 1.0f, 1.0f);
        drawCircle(PosBird_x + 7, PosBird_y + 5, 5);
        glColor3f(0.0f, 0.5f, 1.0f);
        drawCircle(PosBird_x + 7, PosBird_y + 5, 3);
        glColor3f(0.0f, 0.0f, 0.0f);
        drawCircle(PosBird_x + 7, PosBird_y + 5, 1.5f);

        // Beak
        glColor3f(0.9f, 0.9f, 0.0f);
        glBegin(GL_TRIANGLES);
        glVertex2f(PosBird_x + radius, PosBird_y + 2);
        glVertex2f(PosBird_x + radius, PosBird_y - 2);
        glVertex2f(PosBird_x + radius + 10, PosBird_y);
        glEnd();

        // Wing
        glColor3f(0.9f, 0.9f, 0.9f);
        glBegin(GL_QUADS);
        glVertex2f(PosBird_x - 5, PosBird_y + 5);
        glVertex2f(PosBird_x - 5, PosBird_y - 15);
        glVertex2f(PosBird_x - 15, PosBird_y - 17);
        glVertex2f(PosBird_x - 15, PosBird_y - 2);
        glEnd();
        glColor3f(0.9f, 0.9f, 0.9f);
        drawCircle(-0.41f, PosBird_y - 0.005f, 0.008f);   
        drawCircle(-0.41f, PosBird_y - 0.035f, 0.008f);  
        drawCircle(-0.49f, PosBird_y - 0.055f, 0.008f);   
        drawCircle(-0.49f, PosBird_y - 0.025f, 0.008f);  
    }

    // Update bird position and check collision
    void updateBird() {
        velocity += gravity;
        PosBird_y += velocity;

        if (PosBird_y - radius < 70.0f) {
            PosBird_y = 70.0f + radius;
            velocity = 0;
            gameOver = true; 
        }

        if (PosBird_y + radius > 600.0f) {
            PosBird_y = 600.0f - radius;
            velocity = 0;
            gameOver = true; 
        }
    }

    // Bird jump
    void jump() {
        velocity = jumpForce;
    }
};