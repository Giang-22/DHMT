/*Chương trình chiếu sáng Blinn-Phong cho 4 khối: Lập phương, Hình trụ, Hình cầu, Hình lăng trụ tam giác*/

#include "Angel.h"

typedef vec4 point4;
typedef vec4 color4;

using namespace std;

// ===== Khai báo số lượng đỉnh =====
const int NumPointsCube = 36;     // 12 tam giác
const int NumPointsCylinder = 36 * 20 * 6 + 216; // slices * stacks * 6 đỉnh/tam giác
const int NumPointsSphere = 36 * 18 * 6; // slices * stacks * 6
const int NumPointsPrism = 18;     // 6 tam giác
const int NumPointsAll = NumPointsCube + NumPointsCylinder + NumPointsSphere + NumPointsPrism;

point4 points[NumPointsAll];
color4 colors[NumPointsAll];
vec3   normals[NumPointsAll];

// Offset trong buffer
int IndexCube = 0;
int IndexCylinder = NumPointsCube;
int IndexSphere = NumPointsCube + NumPointsCylinder;
int IndexPrism = NumPointsCube + NumPointsCylinder + NumPointsSphere;

// Shader + ma trận
GLuint program;
mat4 model;
GLuint model_loc;
mat4 projection;
GLuint projection_loc;
mat4 view;
GLuint view_loc;

GLfloat theta[3] = { 0, 0, 0 };
GLfloat dr = 5;

// Biến lưu hình hiện tại
int currentShape = 1; // 1=cube, 2=cylinder, 3=sphere, 4=prism

// ====== Khởi tạo Cube ======
point4 vertices[8];
color4 vertex_colors[8];
int Index = 0;

void initCube()
{
    vertices[0] = point4(-0.5, -0.5, 0.5, 1.0);
    vertices[1] = point4(-0.5, 0.5, 0.5, 1.0);
    vertices[2] = point4(0.5, 0.5, 0.5, 1.0);
    vertices[3] = point4(0.5, -0.5, 0.5, 1.0);
    vertices[4] = point4(-0.5, -0.5, -0.5, 1.0);
    vertices[5] = point4(-0.5, 0.5, -0.5, 1.0);
    vertices[6] = point4(0.5, 0.5, -0.5, 1.0);
    vertices[7] = point4(0.5, -0.5, -0.5, 1.0);

    vertex_colors[0] = color4(0.0, 0.0, 0.0, 1.0);
    vertex_colors[1] = color4(1.0, 0.0, 0.0, 1.0);
    vertex_colors[2] = color4(1.0, 1.0, 0.0, 1.0);
    vertex_colors[3] = color4(0.0, 1.0, 0.0, 1.0);
    vertex_colors[4] = color4(0.0, 0.0, 1.0, 1.0);
    vertex_colors[5] = color4(1.0, 0.0, 1.0, 1.0);
    vertex_colors[6] = color4(1.0, 0.5, 0.0, 1.0);
    vertex_colors[7] = color4(0.0, 1.0, 1.0, 1.0);
}

void quad(int a, int b, int c, int d)
{
    vec4 u = vertices[b] - vertices[a];
    vec4 v = vertices[c] - vertices[b];
    vec3 normal = normalize(cross(u, v));

    points[Index] = vertices[a]; colors[Index] = vertex_colors[a]; normals[Index] = normal; Index++;
    points[Index] = vertices[b]; colors[Index] = vertex_colors[b]; normals[Index] = normal; Index++;
    points[Index] = vertices[c]; colors[Index] = vertex_colors[c]; normals[Index] = normal; Index++;
    points[Index] = vertices[a]; colors[Index] = vertex_colors[a]; normals[Index] = normal; Index++;
    points[Index] = vertices[c]; colors[Index] = vertex_colors[c]; normals[Index] = normal; Index++;
    points[Index] = vertices[d]; colors[Index] = vertex_colors[d]; normals[Index] = normal; Index++;
}

void makeColorCube()
{
    quad(1, 0, 3, 2);
    quad(2, 3, 7, 6);
    quad(3, 0, 4, 7);
    quad(6, 5, 1, 2);
    quad(4, 5, 6, 7);
    quad(5, 4, 0, 1);
}

// ====== Hình trụ tròn ======
void generateCylinder(int slices = 36, int stacks = 20)
{
    int idx = IndexCylinder;
    float radius = 0.5f, height = 1.0f;
    float dTheta = 2 * M_PI / slices;

    // ===== MẶT BÊN =====
    for (int i = 0; i < slices; i++) {
        float th1 = i * dTheta, th2 = (i + 1) * dTheta;
        for (int j = 0; j < stacks; j++) {
            float z1 = -height / 2 + j * (height / stacks);
            float z2 = -height / 2 + (j + 1) * (height / stacks);

            point4 p1(radius * cos(th1), radius * sin(th1), z1, 1);
            point4 p2(radius * cos(th2), radius * sin(th2), z1, 1);
            point4 p3(radius * cos(th2), radius * sin(th2), z2, 1);
            point4 p4(radius * cos(th1), radius * sin(th1), z2, 1);

            vec3 normal = normalize(vec3(cos(th1), sin(th1), 0));

            points[idx] = p1; colors[idx] = color4(0, 0.8, 1, 1); normals[idx] = normal; idx++;
            points[idx] = p2; colors[idx] = color4(0, 0.8, 1, 1); normals[idx] = normal; idx++;
            points[idx] = p3; colors[idx] = color4(0, 0.8, 1, 1); normals[idx] = normal; idx++;

            points[idx] = p1; colors[idx] = color4(0, 0.8, 1, 1); normals[idx] = normal; idx++;
            points[idx] = p3; colors[idx] = color4(0, 0.8, 1, 1); normals[idx] = normal; idx++;
            points[idx] = p4; colors[idx] = color4(0, 0.8, 1, 1); normals[idx] = normal; idx++;
        }
    }

    // ===== ĐÁY DƯỚI (z = -h/2) =====
    vec3 normalBottom(0, 0, -1);
    for (int i = 0; i < slices; i++) {
        float th1 = i * dTheta, th2 = (i + 1) * dTheta;
        point4 center(0, 0, -height / 2, 1);
        point4 p1(radius * cos(th1), radius * sin(th1), -height / 2, 1);
        point4 p2(radius * cos(th2), radius * sin(th2), -height / 2, 1);

        points[idx] = center; normals[idx] = normalBottom; idx++;
        points[idx] = p2;     normals[idx] = normalBottom; idx++;
        points[idx] = p1;     normals[idx] = normalBottom; idx++;
    }

    // ===== ĐÁY TRÊN (z = +h/2) =====
    vec3 normalTop(0, 0, 1);
    for (int i = 0; i < slices; i++) {
        float th1 = i * dTheta, th2 = (i + 1) * dTheta;
        point4 center(0, 0, height / 2, 1);
        point4 p1(radius * cos(th1), radius * sin(th1), height / 2, 1);
        point4 p2(radius * cos(th2), radius * sin(th2), height / 2, 1);

        points[idx] = center; normals[idx] = normalTop; idx++;
        points[idx] = p1;     normals[idx] = normalTop; idx++;
        points[idx] = p2;     normals[idx] = normalTop; idx++;
    }
}


// ====== Hình cầu ======
void generateSphere(int slices = 36, int stacks = 18)
{
    int idx = IndexSphere;
    float radius = 0.5f;

    for (int i = 0; i < stacks; i++) {
        float phi1 = M_PI * i / stacks;
        float phi2 = M_PI * (i + 1) / stacks;

        for (int j = 0; j < slices; j++) {
            float th1 = 2 * M_PI * j / slices;
            float th2 = 2 * M_PI * (j + 1) / slices;

            point4 p1(radius * sin(phi1) * cos(th1), radius * cos(phi1), radius * sin(phi1) * sin(th1), 1);
            point4 p2(radius * sin(phi1) * cos(th2), radius * cos(phi1), radius * sin(phi1) * sin(th2), 1);
            point4 p3(radius * sin(phi2) * cos(th2), radius * cos(phi2), radius * sin(phi2) * sin(th2), 1);
            point4 p4(radius * sin(phi2) * cos(th1), radius * cos(phi2), radius * sin(phi2) * sin(th1), 1);

            vec3 n1 = normalize(vec3(p1.x, p1.y, p1.z));

            points[idx] = p1; colors[idx] = color4(1, 0.8, 0, 1); normals[idx] = n1; idx++;
            points[idx] = p2; colors[idx] = color4(1, 0.8, 0, 1); normals[idx] = n1; idx++;
            points[idx] = p3; colors[idx] = color4(1, 0.8, 0, 1); normals[idx] = n1; idx++;
            points[idx] = p1; colors[idx] = color4(1, 0.8, 0, 1); normals[idx] = n1; idx++;
            points[idx] = p3; colors[idx] = color4(1, 0.8, 0, 1); normals[idx] = n1; idx++;
            points[idx] = p4; colors[idx] = color4(1, 0.8, 0, 1); normals[idx] = n1; idx++;
        }
    }
}

// Hình lăng trụ tam giác
void generatePrism()
{
    int idx = IndexPrism;
    float h = 1.0f, r = 0.5f;

    point4 A(-r, -0.5, 0, 1), B(r, -0.5, 0, 1), C(0, -0.5, r, 1);
    point4 A2(A.x, A.y + h, A.z, 1), B2(B.x, B.y + h, B.z, 1), C2(C.x, C.y + h, C.z, 1);

    // đáy
    points[idx] = A; colors[idx] = color4(0.8, 0.2, 0.8, 1); normals[idx] = vec3(0, -1, 0); idx++;
    points[idx] = B; colors[idx] = color4(0.8, 0.2, 0.8, 1); normals[idx] = vec3(0, -1, 0); idx++;
    points[idx] = C; colors[idx] = color4(0.8, 0.2, 0.8, 1); normals[idx] = vec3(0, -1, 0); idx++;
    // mặt trên
    points[idx] = A2; colors[idx] = color4(0.8, 0.2, 0.8, 1); normals[idx] = vec3(0, 1, 0); idx++;
    points[idx] = C2; colors[idx] = color4(0.8, 0.2, 0.8, 1); normals[idx] = vec3(0, 1, 0); idx++;
    points[idx] = B2; colors[idx] = color4(0.8, 0.2, 0.8, 1); normals[idx] = vec3(0, 1, 0); idx++;
    // các mặt bên
    points[idx] = A; points[idx + 1] = B; points[idx + 2] = B2;
    points[idx + 3] = A; points[idx + 4] = B2; points[idx + 5] = A2; idx += 6;
    points[idx] = B; points[idx + 1] = C; points[idx + 2] = C2;
    points[idx + 3] = B; points[idx + 4] = C2; points[idx + 5] = B2; idx += 6;
    points[idx] = C; points[idx + 1] = A; points[idx + 2] = A2;
    points[idx + 3] = C; points[idx + 4] = A2; points[idx + 5] = C2; idx += 6;

    for (int k = IndexPrism; k < idx; k++) colors[k] = color4(0.8, 0.2, 0.8, 1);
}

// ====== Tổng hợp hình học ======
void generateGeometry()
{
    initCube();
    makeColorCube();
    generateCylinder();
    generateSphere();
    generatePrism();
}

// ====== Buffer ======
void initGPUBuffers(void)
{
    GLuint vao; glGenVertexArrays(1, &vao); glBindVertexArray(vao);
    GLuint buffer; glGenBuffers(1, &buffer); glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(colors) + sizeof(normals), NULL, GL_STATIC_DRAW);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(points), points);
    glBufferSubData(GL_ARRAY_BUFFER, sizeof(points), sizeof(colors), colors);
    glBufferSubData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(colors), sizeof(normals), normals);
}

// ====== Shader setup ======
color4 light_diffuse(1.0, 1.0, 1.0, 1.0);
void setMaterial(color4 light_disffuse,color4 diffuse, color4 specular) {
    point4 light_position(0.0, 0.0, 1.0, 0.0);
    color4 light_ambient(0.2, 0.2, 0.2, 1.0);
    color4 light_specular(1.0, 1.0, 1.0, 1.0);

    color4 ambient(1.0, 1.0, 1.0, 1.0);
    color4 ambient_product = light_ambient * ambient;
    color4 diffuse_product = light_diffuse * diffuse;
    color4 specular_product = light_specular * specular;
    float shininess = 100;

    glUniform4fv(glGetUniformLocation(program, "AmbientProduct"), 1, ambient_product);
    glUniform4fv(glGetUniformLocation(program, "DiffuseProduct"), 1, diffuse_product);
    glUniform4fv(glGetUniformLocation(program, "SpecularProduct"), 1, specular_product);
    glUniform4fv(glGetUniformLocation(program, "LightPosition"), 1, light_position);
    glUniform1f(glGetUniformLocation(program, "Shininess"), shininess);
}

void shaderSetup(void)
{
    program = InitShader("vshader1.glsl", "fshader1.glsl");
    glUseProgram(program);

    GLuint loc_vPosition = glGetAttribLocation(program, "vPosition");
    glEnableVertexAttribArray(loc_vPosition);
    glVertexAttribPointer(loc_vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

    GLuint loc_vColor = glGetAttribLocation(program, "vColor");
    glEnableVertexAttribArray(loc_vColor);
    glVertexAttribPointer(loc_vColor, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(sizeof(points)));

    GLuint loc_vNormal = glGetAttribLocation(program, "vNormal");
    glEnableVertexAttribArray(loc_vNormal);
    glVertexAttribPointer(loc_vNormal, 3, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(sizeof(points) + sizeof(colors)));

    model_loc = glGetUniformLocation(program, "Model");
    projection_loc = glGetUniformLocation(program, "Projection");
    view_loc = glGetUniformLocation(program, "View");

    glEnable(GL_DEPTH_TEST);
    glClearColor(1.0, 1.0, 1.0, 1.0);
}

void hinhLapPhuong() {
    setMaterial(light_diffuse, color4(1, 0, 0, 1), color4(1, 0, 0, 1));
    mat4 instance = Scale(0.5,0.5,0.5);
    glUniformMatrix4fv(model_loc, 1, GL_TRUE, instance * model);
    glDrawArrays(GL_TRIANGLES, IndexCube, NumPointsCube);
}
void hinhTru(GLfloat x, GLfloat y, GLfloat z) {
    setMaterial(light_diffuse, color4(0, 0.8, 1, 1), color4(0, 0.8, 1, 1));
    mat4 instance = Translate(x,y,z) * Scale(0.5, 0.5, 0.5);
    glUniformMatrix4fv(model_loc, 1, GL_TRUE, instance * model);
    glDrawArrays(GL_TRIANGLES, IndexCylinder, NumPointsCylinder);
}
void hinhCau() {
    setMaterial(light_diffuse,color4(1, 0.8, 0, 1), color4(1, 0.8, 0, 1));
    mat4 instance = Translate(-0.6, 0, 0) * Scale(0.5, 0.5, 0.5);
    glUniformMatrix4fv(model_loc, 1, GL_TRUE, instance * model);
    glDrawArrays(GL_TRIANGLES, IndexSphere, NumPointsSphere);
}
void hinhLangTru() {
    setMaterial(light_diffuse, color4(1, 1, 0, 1), color4(1, 1, 0, 1));
    mat4 instance = Translate(1.2, 0, 0) * Scale(0.5, 0.5, 0.5);
    glUniformMatrix4fv(model_loc, 1, GL_TRUE, instance * model);
    glDrawArrays(GL_TRIANGLES, IndexPrism, NumPointsPrism);
}

void camera()
{
    vec4 eye(0, 0, 2, 1), at(0, 0, 0, 1), up(0, 1, 0, 0);
    view = LookAt(eye, at, up);
    glUniformMatrix4fv(view_loc, 1, GL_TRUE, view);
    projection = Frustum(-1, 1, -1, 1, 1, 4);
    glUniformMatrix4fv(projection_loc, 1, GL_TRUE, projection);
}
// ====== Display ======
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    camera();
    hinhLapPhuong();
    hinhTru(0.6, 0, 0);
    hinhTru(-1.2, 0, 0);
    hinhCau();
    hinhLangTru();
    glutSwapBuffers();
}


void keyboard(unsigned char key, int x, int y)
{
    switch (key) {
    case 033: exit(0);
    case 'x': model *= RotateX(dr); break;
    case 'X': model *= RotateX(-dr); break;
    case 'y': model *= RotateY(dr); break;
    case 'Y': model *= RotateY(-dr); break;
    case 'z': model *= RotateZ(dr); break;
    case 'Z': model *= RotateZ(-dr); break;
    case '1': currentShape = 1; break;
    case '2': currentShape = 2; break;
    case '3': currentShape = 3; break;
    case '4': currentShape = 4; break;
    /*case 'o': light_diffuse = color4(0, 0, 0, 1);*/
    }
    glutPostRedisplay();
}

// ====== Main ======
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(640, 640);
    glutInitWindowPosition(100, 150);
    glutCreateWindow("Cube, Cylinder, Sphere, Prism");

    glewInit();
    generateGeometry();
    initGPUBuffers();
    shaderSetup();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
