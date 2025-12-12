#include <stdio.h>
#include <math.h>

struct vec4 {
    float x, y, z, w;
    vec4(float x = 0, float y = 0, float z = 0, float w = 0):
        x(x), y(y), z(z), w(w)
    {}
};

struct vec2 {
    float x, y;
    vec2(float x = 0, float y = 0):
        x(x), y(y)
    {}
    vec2 yx() const { return vec2(y, x); }
    vec4 xyyx() const { return vec4(x, y, y, x); }
};

vec2 operator *(const vec2 &a, float s) { return vec2(a.x*s, a.y*s); }
vec2 operator +(const vec2 &a, float s) { return vec2(a.x+s, a.y+s); }
vec2 operator *(float s, const vec2 &a) { return a*s; }
vec2 operator -(const vec2 &a, const vec2 &b) { return vec2(a.x-b.x, a.y-b.y); }
vec2 operator +(const vec2 &a, const vec2 &b) { return vec2(a.x+b.x, a.y+b.y); }
vec2 operator *(const vec2 &a, const vec2 &b) { return vec2(a.x*b.x, a.y*b.y); }
vec2 operator /(const vec2 &a, float s) { return vec2(a.x/s, a.y/s); }

float dot(const vec2 &a, const vec2 &b) { return a.x*b.x + a.y*b.y; }
vec2 abs(const vec2 &a) { return vec2(fabsf(a.x), fabsf(a.y)); }
vec2 &operator +=(vec2 &a, const vec2 &b) { a = a + b; return a; }
vec2 &operator +=(vec2 &a, float s) { a = a + s; return a; }
vec2 cos(const vec2 &a) { return vec2(cosf(a.x), cosf(a.y)); }
vec4 sin(const vec4 &a) { return vec4(sinf(a.x), sinf(a.y), sinf(a.z), sinf(a.w)); }
vec4 exp(const vec4 &a) { return vec4(expf(a.x), expf(a.y), expf(a.z), expf(a.w)); }
vec4 tanh(const vec4 &a) { return vec4(tanhf(a.x), tanhf(a.y), tanhf(a.z), tanhf(a.w)); }
vec4 operator +(const vec4 &a, float s) { return vec4(a.x+s, a.y+s, a.z+s, a.w+s); }
vec4 operator *(const vec4 &a, float s) { return vec4(a.x*s, a.y*s, a.z*s, a.w*s); }
vec4 operator *(float s, const vec4 &a) { return a*s; }
vec4 operator +(const vec4 &a, const vec4 &b) { return vec4(a.x+b.x, a.y+b.y, a.z+b.z, a.w+b.w); }
vec4 &operator +=(vec4 &a, const vec4 &b) { a = a + b; return a; }
vec4 operator -(float s, const vec4 &a) { return vec4(s-a.x, s-a.y, s-a.z, s-a.w); }
vec4 operator /(const vec4 &a, const vec4 &b) { return vec4(a.x/b.x, a.y/b.y, a.z/b.z, a.w/b.w); }

int isInsideTriangle(const vec2& p, const vec2& a, const vec2& b, const vec2& c) {
    // Edge function for checking if point is inside triangle
    float area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);

    float s1 = (p.x - a.x) * (b.y - a.y) - (p.y - a.y) * (b.x - a.x);
    float s2 = (p.x - b.x) * (c.y - b.y) - (p.y - b.y) * (c.x - b.x);
    float s3 = (p.x - c.x) * (a.y - c.y) - (p.y - c.y) * (a.x - c.x);

    return (s1 >= 0 && s2 >= 0 && s3 >= 0) || (s1 <= 0 && s2 <= 0 && s3 <= 0);
}

int main()
{
    char buf[256];
    const char *output_path = "output.ppm";
    FILE *f = fopen(output_path, "wb");
    int w = 16*60;
    int h = 9*60;
    fprintf(f, "P6\n");
    fprintf(f, "%d %d\n", w, h);
    fprintf(f, "255\n");
    vec2 r = {(float)w, (float)h};
    // float t = ((float)i/240)*2*M_PI;

    // Define the triangle vertices
    vec2 A(w * 0.50f, h * 0.75f);
    vec2 B(w * 0.75f, h * 0.25f);
    vec2 C(w * 0.25f, h * 0.25f);

    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            vec4 o = {0, 0, 0, 1}; // Default color is black (background)
            // vec2 FC = {(float)x, (float)y};
            vec2 FC = {(float)x, (float)(h - 1 - y)}; // flip vertically

            // Check if the pixel is inside the triangle
            if (isInsideTriangle(FC, A, B, C)) {
                o = vec4(0, 1, 0, 1); // Color the pixel red if inside the triangle
            }

            fputc((unsigned char)(o.x * 255), f);
            fputc((unsigned char)(o.y * 255), f);
            fputc((unsigned char)(o.z * 255), f);
        }
    }
    fclose(f);
    printf("Generated %s\n", output_path);
    return 0;
}

