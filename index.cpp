#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

#define PI 3.14159265359

char love[20][43] = {
    "1111111111111111111111111111111111111111111",
    "11111111110000000000000111111111000000111111",
    "111111110000000000000000011111110000000000111",
    "1111111000000000000000000011111000000000000011",
    "111111000110001100000011111011000011000000000011",
    "111110000100001000000000000001000000000000000001",
    "111110000000000000000000000001000000000000000001",
    "111110000000000000000000000000000000000000000001",
    "111110000000000000000000000000000000000000000001",
    "100000000000000000000000000000000000000000000011",
    "100001110001110001110001100000000000000000000011",
    "111111100011111000111110001100000000000000000111",
    "111111110000000000000000000000000000000000000111",
    "111111111000111111111111111000110000000000000111",
    "111110001111111111111111111111110001000000000001",
    "111110000000000000000000000000000000000000000001",
    "111110000000000000000000000000000000000000000001",
    "111110000000000000000000000000000000000000000001",
    "111110001111111111111111111111111000000000000001",
    "111111110000000000000000000000000000000000000111"
};

void gotoxy(int x, int y) {
    HANDLE hout = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = { (short)x, (short)y };
    SetConsoleCursorPosition(hout, pos);
}

void SetColor(int color) {
    if (color == 0) color = 0x04;
    HANDLE hCon = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hCon, color);
}

void showsnow() {
    SetColor(rand() % 16);
    int x = rand() % 120;
    int y = rand() % 40;
    gotoxy(x, y);
    putchar('.');
}

float sdCircle(float px, float py, float r) {
    float dx = px, dy = py;
    return sqrt(dx * dx + dy * dy) - r;
}

float opUnion(float d1, float d2) {
    return d1 < d2 ? d1 : d2;
}

#define T(t) (t)
#define R(r) (r)
#define X(x) (x)
#define Y(y) (y)
#define Z(z) (z)
#define Q(x, y, z) (x), (y), (z)

#define ROTX(x, y, z, t) X(x), Y(y * cos(T(t)) - z * sin(T(t))), Z(y * sin(T(t)) + z * cos(T(t)))
#define ROTY(x, y, z, t) X(x * cos(T(t)) - z * sin(T(t))), Y(y), Z(x * sin(T(t)) + z * cos(T(t)))
#define ROTZ(x, y, z, t) X(x * cos(T(t)) - y * sin(T(t))), Y(x * sin(T(t)) + y * cos(T(t))), Z(z)

#define SCALE(x, y, z, r) X((x) * R(r)), Y((y) * R(r)), Z((z) * R(r))
#define TRANS(x, y, z, tx, ty, tz) X((x) + X(tx)), Y((y) + Y(ty)), Z((z) + Z(tz))

#define S(s) (s)
#define E(e) (e)
#define C(c) (c)
#define T2(t) (t)
#define ROT(x, y, z, t) ROTZ(ROTY(ROTX(x, y, z, T(t)), T(t)), T(t))

float sdBox(float x, float y, float z, float sx, float sy, float sz) {
    float dx = abs(x) - sx;
    float dy = abs(y) - sy;
    float dz = abs(z) - sz;
    return sqrt(max(0.0f, dx) * max(0.0f, dx) + max(0.0f, dy) * max(0.0f, dy) + max(0.0f, dz) * max(0.0f, dz)) + min(0.0f, max(dx, max(dy, dz)));
}

float sdTorus(float x, float y, float z, float r1, float r2) {
    float d2 = sqrt(x * x + y * y) - r1;
    return sqrt(d2 * d2 + z * z) - r2;
}

float sdCone(float x, float y, float z, float h, float r) {
    float q = sqrt(x * x + z * z);
    return max(q * h - r * y, r * q + h * y) / sqrt(h * h + r * r) - h / 2.0f;
}

float map(float x, float y, float z, float time) {
    float d = 1000.0f;
    d = opUnion(d, sdTorus(ROTY(x, y, z, time), 0.5f, 0.1f));
    d = opUnion(d, sdBox(ROTY(x, y, z, time), 0.8f, 0.2f, 0.2f));
    d = opUnion(d, sdCone(ROTY(x, y, z, time), 0.5f, 0.2f, 0.1f));
    return d;
}

// Hàm này dường như không phải là một hàm SDF tiêu chuẩn mà là một macro
// đã được định nghĩa lại ở dòng 64, nhưng không được hiển thị đầy đủ
// Do đó, tôi sẽ đặt lại định nghĩa như đã thấy ở dòng 64
// #define T px+scale*r*cosf(theta), py+scale*r*sin(theta)

int ribbon() {
    float px = 0.0f; 
    float py = 0.0f; 
    float r = 0.0f;
    float theta = 0.0f;
    
    // Giả định đây là phần còn thiếu của một hàm (có thể là một SDF dựa trên tọa độ cực)
    // Tên hàm 'ribbon' không khớp với định nghĩa macro ở dòng 64
    // Tôi sẽ dựa vào cách nó được sử dụng trong hàm main để đưa ra một giá trị
    
    // Nếu nó trả về giá trị 1 hoặc 0 (true/false)
    return rand() % 2; 
}


int main(int argc, char* argv[]) {
    // Đặt mã output console thành 437 (Mã DOS) để hiển thị ký tự đặc biệt
    SetConsoleOutputCP(437); 
    
    // Xử lý tham số dòng lệnh
    int n = argc > 1 ? atoi(argv[1]) : 3;
    float zoom = argc > 2 ? atof(argv[2]) : 1.0f;
    
    // Khởi tạo bộ sinh số ngẫu nhiên
    srand(time(NULL)); 

    // Vòng lặp chính
    for (float sy = 0.8f; sy > -0.02f / zoom; sy -= 0.02f / zoom) {
        
        // Di chuyển con trỏ lên đầu dòng
        putchar('\n');
        
        // Vòng lặp quét theo trục x
        for (float sx = -0.35f; sx < 0.35f; sx += 0.01f / zoom) {
            
            // Xử lý hiển thị tuyết (hiệu ứng không liên tục)
            if (rand() % 100 == 0) {
                showsnow();
            }

            // Tính toán khoảng cách (SDF) cho hình trái tim (map)
            float f = map(sx, sy, 0.0f, (float)n);

            // Kiểm tra điều kiện SDF
            if (f < 0.0f) {
                
                // Điều kiện sy < 0.1f dường như để kiểm tra phần dưới của hình
                if (sy < 0.1f) {
                    
                    // Thiết lập màu ngẫu nhiên cho phần dưới của hình
                    SetColor(rand() % 16);
                    
                    // Vẽ ký tự đặc biệt (có thể là khối đặc)
                    putchar('\x3'); 
                } else {
                    
                    // Xử lý vẽ ruy băng (ribbon) hoặc phần còn lại của hình
                    if (ribbon()) {
                        putchar('-'); // Ký tự ruy băng 1
                    } else {
                        SetColor(rand() % 16);
                        putchar('\x3'); // Ký tự ruy băng 2 hoặc phần hình còn lại
                    }
                }
            } else {
                // Vẽ khoảng trắng (không thuộc hình)
                putchar(' ');
            }
        }
    }
    
    // Giữ console mở để xem kết quả
    getchar();
    return 0;
}
