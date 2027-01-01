//Mahnoor Tariq BSCS26050

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
#include <cmath>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.
Picture saved;
const int TOOL_BRUSH = 0;
const int TOOL_LINE = 1;
const int TOOL_RECT = 2;
const int TOOL_CIRCLE = 3;
const int TOOL_TRIANGLE = 4;
const int NUM_COLOURS = 8;
int colours[NUM_COLOURS][3] = { { 0,0,0 },{255,255,255},{ 255,0,0 },{ 0,255,0 },{ 0,0,255 },{ 255,255,0 },{ 255,165,0 },{ 255,0,255 }};  //an array to store the colours
// order of colours: black white red green blue yellow orange and purple

void set_pixel(Picture& p,int x, int y, int r, int g, int b) {
    if (x < p.W && x >= 0 && y >= 0 && y < p.H) {
        if (r >= 0 && r < 256 && g >= 0 && g < 256 && b >= 0 && b < 256) {
            p.pic[y][x][0] = r;
            p.pic[y][x][1] = g;
            p.pic[y][x][2] = b;
        }
    }
}

void fill_canvas(Picture& p, int r, int g, int b) {
    int y = 0;
    while (y < p.H) {
        int x = 0;
        while (x < p.W) {
            set_pixel(p, x, y, r, g, b);
            x++;
        }
        y++;
    }
}

void draw_dot(Picture& p, int x, int y, int size,int r,int g,int b) {
    int dy = -size;
    int dx = -size;
    while (dy <= size) {
        while (dx <= size) {
            set_pixel(p, dx + x, dy + y, r, g, b); //x and y are the centre 
            dx++;
        }
        dx = 0;
        dy++;
    }
}

void draw_line(Picture& p, int x1, int y1, int x2, int y2,int size,int r, int g, int b) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    int steps;
    if (abs(dy) > abs(dx)) {
        steps = abs(dy);
    }
    else {
        steps = abs(dx);
    }
    if (steps == 0) {
        draw_dot(p, x1, y1,size, r, g, b);
    }
    else {
        double sx = (double)dx / steps;  //how much x and y change per step
        double sy = (double)dy / steps;
        double curr_x = x1;
        double curr_y = y1;
        int i = 0;
        while (i < steps + 1) {
            draw_dot(p, int(curr_x+0.5), int(curr_y+0.5), size, r, g, b); //to round the numbers off
            curr_x += sx;
            curr_y += sy;
            i++;
        }
    }

}

void rectangle(Picture& p, int x1, int y1, int x2, int y2, int size, int r, int g, int b, bool filled) {
    int left_edge, right_edge, top, bottom;
    if (x1 > x2) {
        right_edge = x1;
        left_edge = x2;
    }
    else {
        right_edge = x2;
        left_edge = x1;
    }
    if (y1 > y2) {
        top = y2;
        bottom = y1;
    }
    else {
        top = y1;
        bottom = y2;
    }

    if (filled == true) {
        int i = top;
        int j = left_edge;
        while (i <= bottom) {
            while (j <= right_edge) {
                set_pixel(p, j, i, r, g, b);
                j++;
            }
            j = left_edge;
            i++;
        }
    }
    else {
        draw_line(p, x1, y1, x1, y2, size, r, g, b); //top horizontal
        draw_line(p, x1, y1, x2, y1, size, r, g, b); //left vertical
        draw_line(p, x2, y2, x1, y2, size, r, g, b); //right vertical
        draw_line(p, x2, y2, x2, y1, size, r, g, b); //bottom horizontal
    }
}

void circle(Picture& p, int x, int y, int radius, int thickness, int r, int g, int b, bool filled) {
    int dy, dx; //how far a pixel is from the centre
    if (filled == true) {
        int i = 0;
        int j = 0;
        while (i < p.H) {
            while (j < p.W) {
                dy = abs(y - j);
                dx = abs(x - i);
                int squared = (dx * dx) + (dy * dy);
                if (squared <= (radius * radius)) {
                    set_pixel(p, i, j, r, g, b);
                }
                j++;
            }
            j = 0;
            i++;
        }
    }
    else {
        int inner = radius - thickness; //to make sure the lines stay on the outer circle and not in any circle inside
        if (inner < 0) {
            inner = 0;
        }
        int i = 0;
        int j = 0;
        while (i < p.H) {
            while (j < p.W) {
                dy = abs(y - j);
                dx = abs(x - i);
                int squared = (dx * dx) + (dy * dy);
                if (squared <= (radius * radius) && squared >= (inner * inner)) {
                    set_pixel(p, i, j, r, g, b);
                }
                j++;
            }
            j = 0;
            i++;
        }
    }
}

void triangle(Picture& p, int x1, int y1, int x2, int y2, int x3, int y3,int thickness,int r, int g, int b) {
    draw_line(p, x1, y1, x2, y2, thickness, r, g, b);
    draw_line(p, x1, y1, x3, y3, thickness, r, g, b);
    draw_line(p, x3, y3, x2, y2, thickness, r, g, b);
}

void copy_picture(Picture& p, Picture& s) {
    s.H = p.H;
    s.W = p.W;
    int i = 0;
    int j = 0;
    while (i < img.H) {
        while (j < img.W) {
            s.pic[i][j][0] = p.pic[i][j][0];
            s.pic[i][j][1] = p.pic[i][j][1];
            s.pic[i][j][2] = p.pic[i][j][2];
            j++;
        }
        j = 0;
        i++;
    }
}


void grey(Picture& img) {
    int y = 0;
    int grey;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            grey = (img.pic[y][x][0] + img.pic[y][x][1] + img.pic[y][x][2]) / 3;
            set_pixel(img, x, y, grey, grey, grey);
            x++;
        }
        y++;
    }
}

void tint(Picture& img, int r, int g, int b, int strength) {
    int y = 0;
    while (y < img.H) {
        int x = 0;
        while (x < img.W) {
            img.pic[y][x][0] += (r - img.pic[y][x][0]) * strength / 100;
            img.pic[y][x][1] += (g - img.pic[y][x][1]) * strength / 100;
            img.pic[y][x][2] += (b - img.pic[y][x][2]) * strength / 100;
            
            x++;
        }
        y++;
    }
}

void red(Picture& img,int strength) {
    tint(img, 255, 0, 0, strength);
}

void mirror(Picture& img, bool vertical) {// vertical = false for horizontal
    if (vertical == true) { //vertical mirror
        int x = 0;
        int y = 0;
        int temp[3]; //stores current pixel colours
        while (x < img.W) {
            while (y < (img.H) / 2) {
                temp[0] = img.pic[y][x][0];
                temp[1] = img.pic[y][x][1];
                temp[2] = img.pic[y][x][2];

                img.pic[y][x][0] = img.pic[img.H - 1 - y][x][0];
                img.pic[y][x][1] = img.pic[img.H - 1 - y][x][1];
                img.pic[y][x][2] = img.pic[img.H - 1 - y][x][2];

                img.pic[img.H - 1 - y][x][0] = temp[0];
                img.pic[img.H - 1 - y][x][1] = temp[1];
                img.pic[img.H - 1 - y][x][2] = temp[2];
                y++;
            }
            y = 0;
            x++;
        }
    }
    else {
        int x = 0;
        int y = 0;
        int temp[3];
        while (x < (img.W) / 2) {
            while (y < img.H) {
                temp[0] = img.pic[y][x][0];
                temp[1] = img.pic[y][x][1];
                temp[2] = img.pic[y][x][2];

                img.pic[y][x][0] = img.pic[y][img.W - 1 - x][0];
                img.pic[y][x][1] = img.pic[y][img.W - 1 - x][1];
                img.pic[y][x][2] = img.pic[y][img.W - 1 - x][2];

                img.pic[y][img.W - 1 - x][0] = temp[0];
                img.pic[y][img.W - 1 - x][1] = temp[1];
                img.pic[y][img.W - 1 - x][2] = temp[2];
                y++;
            }
            y = 0;
            x++;
        }
    }
}

void crop(Picture& p,int x1, int y1, int x2, int y2) {
    int left_edge, right_edge, top, bottom;
    if (x1 > x2) {
        right_edge = x1;
        left_edge = x2;
    }
    else {
        right_edge = x2;
        left_edge = x1;
    }
    if (y1 > y2) {
        top = y2;
        bottom = y1;
    }
    else {
        top = y1;
        bottom = y2;
    }
    if (left_edge < 0) {
        left_edge = 0;
    }
    if (top < 0) {
        top = 0;
    }
    if (right_edge >= p.W) {
        right_edge = p.W - 1;
    }
    if (bottom >= p.H) {
        bottom = p.H - 1;
    }
    if (!(left_edge > right_edge || bottom < top)) {
        int x = 0;
        int y = 0;
        int new_width = right_edge - left_edge + 1;
        int new_height = bottom - top + 1;
        while (x < new_width) {
            while (y < new_height) {
                p.pic[y][x][0] = p.pic[y + top][x + left_edge][0];  //to put the picture to the top left side
                p.pic[y][x][1] = p.pic[y + top][x + left_edge][1];
                p.pic[y][x][2] = p.pic[y + top][x + left_edge][2];

                y++;
            }
            y = 0;
            x++;
        }
        p.W = new_width;
        p.H = new_height;
        
    }
     

}

int main() {
    img.W = 400;
    img.H = 300;
    
    int y = 0;
    fill_canvas(img, 255, 255, 255);

    int brush = 2;
    int tool = TOOL_BRUSH;
    bool fill = false;
    
    int colour_num = 0;

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";
    int prev_x=0;
    int prev_y=0;
    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }
        if (is_key_pressed('Z')) {
            copy_picture(saved, img);
        }
        if (is_key_pressed('1')) {
            tool = TOOL_BRUSH;
            cout << "Current tool: Brush" << endl;
        }
        if (is_key_pressed('2')) {
            tool = TOOL_LINE;
            cout << "Current tool: Line" << endl;
        }
        if (is_key_pressed('3')) {
            tool = TOOL_RECT;
            cout << "Current tool: Rectangle" << endl;
        }
        if (is_key_pressed('4')) {
            tool = TOOL_CIRCLE;
            cout << "Current tool: Circle" << endl;
        }
        if (is_key_pressed('5')) {
            tool = TOOL_TRIANGLE;
            cout << "Current tool: Triangle" << endl;
        }
        if (is_key_pressed(262)) {
            colour_num++;
            if (colour_num > NUM_COLOURS) {
                colour_num = 0;
            }
            cout << "R: " << colours[colour_num][0] << " G: " << colours[colour_num][1] << " B: " << colours[colour_num][2] << "Index: "<< colour_num << endl;
        }
        if (is_key_pressed(263)) {
            colour_num--;
            if (colour_num < 0) {
                colour_num = NUM_COLOURS - 1;
            }
            cout << "R: " << colours[colour_num][0] << " G: " << colours[colour_num][1] << " B: " << colours[colour_num][2] << "Index: " << colour_num << endl;
        }
        if (is_key_pressed('F')) {
            fill = !fill;
            if (fill == true) {
                cout << "Fill shape: Yes" << endl;
            }
            else {
                cout << "Fill shape: No" << endl;
            }
        }
        if (is_key_pressed('H')) {
            mirror(img, false);
        }
        if (is_key_pressed('V')) {
            mirror(img, true);
        }
        if (is_key_pressed('C')) {
            crop(img, 100, 100, 100, 100);
        }
        if (is_key_pressed('G')) {
            copy_picture(img, saved);
            grey(img);
            cout << "Image made greyscale" << endl;
        }
        if (is_key_pressed('R')) {
            copy_picture(img, saved);
            red(img,40);
            cout << "Image made red" << endl;
        }
        if (is_key_pressed('T')) {
            int r = colours[colour_num][0];
            int g = colours[colour_num][1];
            int b = colours[colour_num][2];
            copy_picture(img, saved);
            tint(img,r,g,b,50);
            cout << "Tint added" << endl;
        }
        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            prev_x = pos.x;
            prev_y = pos.y;
            copy_picture(img, saved);
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            if (tool == TOOL_BRUSH) {
                int r = colours[colour_num][0];
                int g = colours[colour_num][1];
                int b = colours[colour_num][2];
                draw_line(img, prev_x, prev_y, pos.x, pos.y, brush, r, g, b);
                prev_x = pos.x;
                prev_y = pos.y;
            }
            else if (tool == TOOL_LINE) {
                int r = colours[colour_num][0];
                int g = colours[colour_num][1];
                int b = colours[colour_num][2];
                copy_picture(saved, img);
                draw_line(img, prev_x, prev_y, pos.x, pos.y, brush, r, g, b);
            }
            else if (tool == TOOL_RECT) {
                int r = colours[colour_num][0];
                int g = colours[colour_num][1];
                int b = colours[colour_num][2];
                copy_picture(saved, img);
                rectangle(img, prev_x, prev_y, pos.x, pos.y, brush, r, g, b, fill);
            }
            else if (tool == TOOL_CIRCLE) {
                int r = colours[colour_num][0];
                int g = colours[colour_num][1];
                int b = colours[colour_num][2];
                copy_picture(saved, img);
                int dx = prev_x - pos.x;
                int dy = prev_y - pos.y;
                int radius = sqrt((dx * dx) + (dy * dy));
                circle(img, prev_x, prev_y, radius, brush, r, g, b, fill);
            }
            
            else if (tool == TOOL_TRIANGLE) {
                int r = colours[colour_num][0];
                int g = colours[colour_num][1];
                int b = colours[colour_num][2];
                copy_picture(saved, img);
                Position right,top,left;
                top.x = prev_x;
                top.y = prev_y;
                right.x = pos.x;
                right.y = pos.y;
                left.x = abs(top.x - right.x);
                left.y = abs(top.y - right.y);
                triangle(img, top.x, top.y, right.x, right.y, left.x, left.y, brush, r, g, b);
            }
            
            
            
        }
    }

    return 0;
}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/