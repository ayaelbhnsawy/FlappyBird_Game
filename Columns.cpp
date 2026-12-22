#include <GL/glut.h>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

const float MIN_GAP = 120.0f;
const float CAP_HEIGHT = 30.0f;
const float CAP_OVERHANG = 6.0f;
extern float GROUND_HEIGHT;

struct Column {
    float x;
    float topHeight;
    float bottomHeight;
    float width;
    float gap;
    bool passed = false;
};

class Columns {
public:
    std::vector<Column> columns;
    //pipes 
    void initColumns() {
        srand(time(0));
        float currentX = 800.0f;

        for (int i = 0; i < 5; ++i) {
            Column col;
            // space between pipes 
            float spacing = 100.0f + rand() % 80;
            col.x = currentX;
            col.width = 50.0f;
            // Ensure enough gap for the bird
            col.gap = MIN_GAP + rand() % 80;

            // Ensure enough gap for the bird
            float gapCenter = GROUND_HEIGHT + 100.0f + rand() % 300;
            col.bottomHeight = gapCenter - col.gap / 2.0f;
            col.topHeight = gapCenter + col.gap / 2.0f;

            // pipes inside screen
            if (col.bottomHeight < GROUND_HEIGHT + CAP_HEIGHT) {
                col.bottomHeight = GROUND_HEIGHT + CAP_HEIGHT;
            }
            if (col.topHeight > 600.0f - CAP_HEIGHT) {
                col.topHeight = 600.0f - CAP_HEIGHT;
            }
            columns.push_back(col);
            currentX += col.width + spacing;
        }
    } 

    //  Draw pipes
    void drawColumns() {
        for (auto& col : columns) {
            float centerX = col.x + col.width / 2.0f;
            float capLeft = col.x - CAP_OVERHANG;
            float capRight = col.x + col.width + CAP_OVERHANG;

            // Top Pipe
            glColor4f(0.400f, 0.835f, 0.459f, 1.0f);
            glBegin(GL_QUADS);
            glVertex2f(col.x, col.topHeight + CAP_HEIGHT);
            glVertex2f(col.x + col.width, col.topHeight + CAP_HEIGHT);
            glVertex2f(col.x + col.width, 600.0f);
            glVertex2f(col.x, 600.0f);
            glEnd();

            glColor4f(0.224f, 0.545f, 0.271f, 1.0f);
            glLineWidth(2.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(col.x, col.topHeight + CAP_HEIGHT);
            glVertex2f(col.x + col.width, col.topHeight + CAP_HEIGHT);
            glVertex2f(col.x + col.width, 600.0f);
            glVertex2f(col.x, 600.0f);
            glEnd();

            // Top Cap
            glColor4f(0.400f, 0.835f, 0.459f, 1.0f);
            glBegin(GL_QUADS);
            glVertex2f(capLeft, col.topHeight);
            glVertex2f(capRight, col.topHeight);
            glVertex2f(capRight, col.topHeight + CAP_HEIGHT);
            glVertex2f(capLeft, col.topHeight + CAP_HEIGHT);
            glEnd();

            glColor4f(0.224f, 0.545f, 0.271f, 1.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(capLeft, col.topHeight);
            glVertex2f(capRight, col.topHeight);
            glVertex2f(capRight, col.topHeight + CAP_HEIGHT);
            glVertex2f(capLeft, col.topHeight + CAP_HEIGHT);
            glEnd();

            // Bottom Pipe
            glColor4f(0.400f, 0.835f, 0.459f, 1.0f);
            glBegin(GL_QUADS);
            glVertex2f(col.x, GROUND_HEIGHT);
            glVertex2f(col.x + col.width, GROUND_HEIGHT);
            glVertex2f(col.x + col.width, col.bottomHeight - CAP_HEIGHT);
            glVertex2f(col.x, col.bottomHeight - CAP_HEIGHT);
            glEnd();

            glColor4f(0.224f, 0.545f, 0.271f, 1.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(col.x, GROUND_HEIGHT);
            glVertex2f(col.x + col.width, GROUND_HEIGHT);
            glVertex2f(col.x + col.width, col.bottomHeight - CAP_HEIGHT);
            glVertex2f(col.x, col.bottomHeight - CAP_HEIGHT);
            glEnd();

            //  Bottom cap
            glColor4f(0.400f, 0.835f, 0.459f, 1.0f);
            glBegin(GL_QUADS);
            glVertex2f(capLeft, col.bottomHeight - CAP_HEIGHT);
            glVertex2f(capRight, col.bottomHeight - CAP_HEIGHT);
            glVertex2f(capRight, col.bottomHeight);
            glVertex2f(capLeft, col.bottomHeight);
            glEnd();

            glColor4f(0.224f, 0.545f, 0.271f, 1.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(capLeft, col.bottomHeight - CAP_HEIGHT);
            glVertex2f(capRight, col.bottomHeight - CAP_HEIGHT);
            glVertex2f(capRight, col.bottomHeight);
            glVertex2f(capLeft, col.bottomHeight);
            glEnd();
        }
    }

    // Update Pipes
    void updateColumns(float speed) {
        for (size_t i = 0; i < columns.size(); ++i) {
            columns[i].x -= speed;

            if (columns[i].x < -columns[i].width) {
                float spacing = 100.0f + rand() % 80;
                float prevX = (i == 0) ? columns.back().x : columns[i - 1].x;
                float prevWidth = (i == 0) ? columns.back().width : columns[i - 1].width;
                columns[i].x = prevX + prevWidth + spacing;

                columns[i].gap = MIN_GAP + rand() % 80;
                float gapCenter = GROUND_HEIGHT + 100.0f + rand() % 300;
                columns[i].bottomHeight = gapCenter - columns[i].gap / 2.0f;
                columns[i].topHeight = gapCenter + columns[i].gap / 2.0f;
                columns[i].passed = false;

                if (columns[i].bottomHeight < GROUND_HEIGHT + CAP_HEIGHT)
                    columns[i].bottomHeight = GROUND_HEIGHT + CAP_HEIGHT;
                if (columns[i].topHeight > 600.0f - CAP_HEIGHT)
                    columns[i].topHeight = 600.0f - CAP_HEIGHT;
            }
        }
    }
};