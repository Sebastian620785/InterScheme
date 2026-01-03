#include <graphics.h>
#include <iostream>
#include <string>

using namespace std;
string getInput() {
    int left = 200, top = 150, right = 600, bottom = 300;
    string input;
    char ch;
    int xText = left + 25;

    int originalColor = getcolor();
    int originalBkColor = getbkcolor();

    setbkcolor(LIGHTGRAY);
    setfillstyle(SOLID_FILL, LIGHTGRAY);
    bar(left, top, right, bottom); 
    setcolor(WHITE);
    rectangle(left, top, right, bottom); 

	settextstyle(8, 0, 1);
    setcolor(BLACK);
    outtextxy(left + 20, top + 20, "Enter a value:");
    rectangle(left + 20, bottom - 50, right - 20, bottom - 20);

    while (true) {
        ch = getch(); 

        if (ch == 13) { 
            setfillstyle(SOLID_FILL, BLACK);
            bar(left, top, right, bottom);

            setcolor(originalColor);
            setbkcolor(originalBkColor);
            return input; 
        } else if (ch == 8) { 
            if (!input.empty()) {
                input.erase(input.size() - 1);
                xText -= 10; 
                setcolor(LIGHTGRAY);
                setfillstyle(SOLID_FILL, LIGHTGRAY);
                bar(left + 20, bottom - 50, right - 20, bottom - 20); 
                setcolor(BLACK);
                rectangle(left + 20, bottom - 50, right - 20, bottom - 20);

                int redrawXText = left + 25;
                for (int i =0;i<input.size();i++) {
                	char c = input[i];
                    char text[2] = {c, '\0'};
                    outtextxy(redrawXText, bottom - 45, text);
                    redrawXText += 10; 
                }
            }
        } else if (ch >= 32 && ch <= 126) { 
            if (xText < right - 30) { 
                input += ch;
                char text[2] = {ch, '\0'};
                outtextxy(xText, bottom - 45, text);
                xText += 10; 
            }
        }
    }
}

