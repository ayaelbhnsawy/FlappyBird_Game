#include <GL/glut.h>
#include <cmath>


static float groundOffset = 0.0f;

class Background {
public:

    // Draw Background
    void drawRectangle(float x1, float y1, float x2, float y2) {
        glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
        glEnd();
    }

    // draw Circle & Half Circle --> Grass and Tree
    void drawArc(float cx, float cy, float radius, float startAngle, float endAngle) {
        glBegin(GL_POLYGON);
        for (float angle = startAngle; angle <= endAngle; angle += 1.0f) {
            float theta = angle * 3.14159f / 180.0f;
            float x = cx + radius * cos(theta);
            float y = cy + radius * sin(theta);
            glVertex2f(x, y);
        }
        glEnd();
    }

    // Background 
    void drawBackground() {
        //Blue
        glColor4f(0.353f, 0.725f, 1.0f, 1.0f);
        drawRectangle(0, 0, 800, 600);
        //Beige
        glColor4f(1.0f, 0.792f, 0.592f, 1.0f);
        drawRectangle(0, 0, 800, 50);
        //Green
        glColor4f(0.400f, 0.835f, 0.459f, 1.0f);
        drawRectangle(0, 50, 800, 60);
        //Brown
        glColor4f(0.612f, 0.420f, 0.235f, 1.0f);
        drawRectangle(0, 60, 800, 70);
    }

    // Grass
    void drawGrass() {
        glColor4f(0.173f, 0.412f, 0.208f, 1.0f);
        drawArc(10, 70, 30, 0, 180);
        drawArc(40, 70, 25, 0, 180);
        drawArc(167, 70, 30, 0, 180);
        drawArc(197, 70, 25, 0, 180);
        drawArc(318, 70, 30, 0, 180);
        drawArc(348, 70, 25, 0, 180);
        drawArc(407, 70, 30, 0, 180);
        drawArc(437, 70, 25, 0, 180);
        drawArc(514, 70, 30, 0, 180);
        drawArc(544, 70, 25, 0, 180);
        drawArc(620, 70, 30, 0, 180);
        drawArc(650, 70, 25, 0, 180);
        drawArc(722, 70, 30, 0, 180);
        drawArc(755, 70, 25, 0, 180);

    }

    // Tree
    void drawTree() {
        // 1
        glColor4f(0.498f, 0.271f, 0.055f, 1.0f);
        drawRectangle(113, 70, 117, 100);

        glColor4f(0.224f, 0.545f, 0.271f, 1.0f);
        drawRectangle(101, 100, 129, 107);
        drawRectangle(94, 107, 135, 116);
        drawRectangle(87, 116, 142, 124);
        drawRectangle(89, 124, 141, 132);
        drawRectangle(94, 132, 134, 140);
        drawRectangle(105, 140, 125, 148);

        // 2
        glColor4f(0.498f, 0.271f, 0.055f, 1.0f);
        drawRectangle(292, 70, 296, 100);

        glColor4f(0.224f, 0.545f, 0.271f, 1.0f);
        drawRectangle(281, 100, 309, 107);
        drawRectangle(274, 107, 315, 116);
        drawRectangle(267, 116, 322, 124);
        drawRectangle(269, 124, 321, 132);
        drawRectangle(274, 132, 314, 140);
        drawRectangle(285, 140, 305, 148);

        // 3
        glColor4f(0.498f, 0.271f, 0.055f, 1.0f);
        drawRectangle(475, 70, 479, 100);

        glColor4f(0.224f, 0.545f, 0.271f, 1.0f);
        drawRectangle(463, 100, 491, 107);
        drawRectangle(456, 107, 497, 116);
        drawRectangle(449, 116, 504, 124);
        drawRectangle(451, 124, 503, 132);
        drawRectangle(456, 132, 496, 140);
        drawRectangle(467, 140, 487, 148);

        // 4
        glColor4f(0.498f, 0.271f, 0.055f, 1.0f);
        drawRectangle(677, 70, 681, 100);

        glColor4f(0.224f, 0.545f, 0.271f, 1.0f);
        drawRectangle(665, 100, 693, 107);
        drawRectangle(658, 107, 699, 116);
        drawRectangle(651, 116, 706, 124);
        drawRectangle(653, 124, 705, 132);
        drawRectangle(658, 132, 698, 140);
        drawRectangle(669, 140, 689, 148);

        // 5
        glColor4f(0.498f, 0.271f, 0.055f, 1.0f);
        drawRectangle(790, 70, 794, 100);

        glColor4f(0.224f, 0.545f, 0.271f, 1.0f);
        drawRectangle(778, 100, 798, 107);
        drawRectangle(771, 107, 798, 116);
        drawRectangle(764, 116, 798, 124);
        drawRectangle(766, 124, 798, 132);
        drawRectangle(771, 132, 798, 140);
        drawRectangle(782, 140, 798, 148);
    }
    
    // Cloud
    void drawCloud() {
        glColor3f(0.95f, 0.95f, 0.95f);
        glColor3f(0.95f, 0.95f, 0.95f);
        // Cloud 1
        drawRectangle(72.2f, 523.0f, 164.0f, 538.0f);
        drawArc(77.0f, 540.7f, 18.0f,0,360);
        drawArc(104.0f, 547.0f, 22.5f, 0, 360);
        drawArc(140.0f, 544.0f, 21.0f, 0, 360);
        drawArc(167.0f, 539.5f, 16.5f, 0, 360);

        // Cloud 2
        drawRectangle(270.2f, 483.0f, 362.0f, 498.0f);
        drawArc(275.0f, 500.7f, 18.0f, 0, 360);
        drawArc(302.0f, 507.0f, 22.5f, 0, 360);
        drawArc(338.0f, 504.0f, 21.0f, 0, 360);
        drawArc(365.0f, 499.5f, 16.5f, 0, 360);

        // Cloud 3
        drawRectangle(460.2f, 523.0f, 552.0f, 538.0f);
        drawArc(465.0f, 540.7f, 18.0f, 0, 360);
        drawArc(492.0f, 547.0f, 22.5f, 0, 360);
        drawArc(528.0f, 544.0f, 21.0f, 0, 360);
        drawArc(555.0f, 539.5f, 16.5f, 0, 360);

        // Cloud 4
        drawRectangle(660.2f, 483.0f, 752.0f, 498.0f);
        drawArc(665.0f, 500.7f, 18.0f, 0, 360);
        drawArc(692.0f, 507.0f, 22.5f, 0, 360);
        drawArc(728.0f, 504.0f, 21.0f, 0, 360);
        drawArc(755.0f, 499.5f, 16.5f, 0, 360);
    }


void updateBackground(float speed) {
    groundOffset += speed;
    if (groundOffset > 800.0f)
        groundOffset = 0.0f;
}
};