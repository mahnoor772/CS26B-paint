//Mahnoor Tariq BSCS26050

#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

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
    while (dy < size) {
        while (dx < size) {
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

int main() {
    img.W = 400;
    img.H = 300;

    int y = 0;
    fill_canvas(img, 255, 255, 255);

    int brush = 2;
   

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";

    while (display(img, 60)) {
        // is_key_pressed: true only ONCE per key press
        if (is_key_pressed('Q')) {
            close_display();   // display() returns false next time, so the loop ends
        }

        // is_mouse_left_pressed: true only in the one frame the button goes down
        if (is_mouse_left_pressed()) {
            Position pos = get_mouse_pos();
            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";
        }

        // is_mouse_left_down: true in EVERY frame while the button is held
        if (is_mouse_left_down()) {
            Position pos = get_mouse_pos();

            // 5x5 patch (25 pixels around cursor), clamped to image bounds
            int dy = -1*brush;
            while (dy <= brush) {
                int dx = -1*brush;
                while (dx <= brush) {
                    int px = pos.x + dx;
                    int py = pos.y + dy;
                    if (px >= 0 && px < img.W && py >= 0 && py < img.H) {
                        set_pixel(img, px, py, 0, 0, 0);
                    }
                    dx++;
                }
                dy++;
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