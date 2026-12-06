#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

static const char *vs =
    "#version 330\n"
    "in vec3 vertexPosition;\n"
    "in vec3 vertexNormal;\n"
    "uniform mat4 mvp;\n"
    "uniform mat4 matModel;\n"
    "uniform mat4 matNormal;\n"
    "out vec3 fragPos;\n"
    "out vec3 fragNormal;\n"
    "void main() {\n"
    "    fragPos = vec3(matModel * vec4(vertexPosition, 1.0));\n"
    "    fragNormal = normalize(vec3(matNormal * vec4(vertexNormal, 0.0)));\n"
    "    gl_Position = mvp * vec4(vertexPosition, 1.0);\n"
    "}\n";

static const char *fs =
    "#version 330\n"
    "in vec3 fragPos;\n"
    "in vec3 fragNormal;\n"
    "uniform vec4 colDiffuse;\n"
    "uniform vec3 viewPos;\n"
    "out vec4 finalColor;\n"
    "void main() {\n"
    "    vec3 N = normalize(fragNormal);\n"
    "    vec3 L = normalize(vec3(0.4, 0.9, 0.5));\n"
    "    vec3 V = normalize(viewPos - fragPos);\n"
    "    vec3 H = normalize(L + V);\n"
    "    float difusa = max(dot(N, L), 0.0);\n"
    "    float brilho = pow(max(dot(N, H), 0.0), 48.0);\n"
    "    vec3 cor = colDiffuse.rgb * (0.25 + 0.75 * difusa) + vec3(0.5) * brilho;\n"
    "    finalColor = vec4(cor, 1.0);\n"
    "}\n";

typedef struct {
    int n;
    int largura;
    int altura;
    float vel;
    float dt;
    float caixa;
    float raio;
} Config;

typedef struct {
    int n;
    float *x, *y, *z;
    float *vx, *vy, *vz;
    float *impacto;
} Sistema;

float aleatorio(float a, float b) {
    return a + ((float)rand() / (float)RAND_MAX) * (b - a);
}

int ler_arquivo(const char *caminho, Config *cfg) {
    FILE *f = fopen(caminho, "r");
    if (!f) return 0;
    char chave[64];
    float valor;
    while (fscanf(f, "%63s = %f", chave, &valor) == 2) {
        if (strcmp(chave, "num_esferas") == 0) cfg->n = (int)valor;
        else if (strcmp(chave, "largura") == 0) cfg->largura = (int)valor;
        else if (strcmp(chave, "altura") == 0) cfg->altura = (int)valor;
        else if (strcmp(chave, "vel_media") == 0) cfg->vel = valor;
        else if (strcmp(chave, "dt") == 0) cfg->dt = valor;
        else if (strcmp(chave, "caixa") == 0) cfg->caixa = valor;
        else if (strcmp(chave, "raio") == 0) cfg->raio = valor;
    }
    fclose(f);
    return 1;
}

void ler_terminal(Config *cfg) {
    char buf[64];
    printf("Parametros (Enter mantem o padrao)\n");

    printf("Numero de esferas [%d]: ", cfg->n);
    if (fgets(buf, sizeof(buf), stdin) && buf[0] != '\n') cfg->n = atoi(buf);

    printf("Velocidade media [%.1f]: ", cfg->vel);
    if (fgets(buf, sizeof(buf), stdin) && buf[0] != '\n') cfg->vel = (float)atof(buf);

    printf("Metade do lado da caixa [%.1f]: ", cfg->caixa);
    if (fgets(buf, sizeof(buf), stdin) && buf[0] != '\n') cfg->caixa = (float)atof(buf);

    printf("Raio das esferas [%.2f]: ", cfg->raio);
    if (fgets(buf, sizeof(buf), stdin) && buf[0] != '\n') cfg->raio = (float)atof(buf);

    printf("Intervalo de tempo dt [%.3f]: ", cfg->dt);
    if (fgets(buf, sizeof(buf), stdin) && buf[0] != '\n') cfg->dt = (float)atof(buf);
}

Config obter_config(void) {
    Config cfg = { 80, 1280, 720, 8.0f, 0.016f, 8.0f, 0.8f };
    int configurado = ler_arquivo("config.txt", &cfg);

    if (!configurado) ler_terminal(&cfg);

    if (cfg.n < 2) cfg.n = 2;
    if (cfg.n > 2000) cfg.n = 2000;
    if (cfg.dt <= 0.0f) cfg.dt = 0.016f;
    if (cfg.raio <= 0.0f) cfg.raio = 0.6f;
    if (cfg.caixa < cfg.raio * 4.0f) cfg.caixa = cfg.raio * 4.0f;
    if (cfg.largura < 200) cfg.largura = 200;
    if (cfg.altura < 200) cfg.altura = 200;
    return cfg;
}

void iniciar(Sistema *s, Config cfg) {
    float lim = cfg.caixa - cfg.raio;

    for (int i = 0; i < s->n; i++) {
        s->impacto[i] = 0.0f;
        for (int t = 0; t < 200; t++) {
            s->x[i] = aleatorio(-lim, lim);
            s->y[i] = aleatorio(-lim, lim);
            s->z[i] = aleatorio(-lim, lim);

            int ok = 1;
            for (int j = 0; j < i; j++) {
                float dx = s->x[i] - s->x[j];
                float dy = s->y[i] - s->y[j];
                float dz = s->z[i] - s->z[j];
                if (dx * dx + dy * dy + dz * dz < 4.0f * cfg.raio * cfg.raio) { ok = 0; break; }
            }
            if (ok) break;
        }

        float dx, dy, dz, mod;
        do {
            dx = aleatorio(-1.0f, 1.0f);
            dy = aleatorio(-1.0f, 1.0f);
            dz = aleatorio(-1.0f, 1.0f);
            mod = sqrtf(dx * dx + dy * dy + dz * dz);
        } while (mod < 0.01f || mod > 1.0f);

        float v = cfg.vel * aleatorio(0.8f, 1.2f);
        s->vx[i] = dx / mod * v;
        s->vy[i] = dy / mod * v;
        s->vz[i] = dz / mod * v;
    }
}

Sistema criar_sistema(Config cfg) {
    Sistema s;
    s.n = cfg.n;
    s.x = malloc(s.n * sizeof(float));
    s.y = malloc(s.n * sizeof(float));
    s.z = malloc(s.n * sizeof(float));
    s.vx = malloc(s.n * sizeof(float));
    s.vy = malloc(s.n * sizeof(float));
    s.vz = malloc(s.n * sizeof(float));
    s.impacto = malloc(s.n * sizeof(float));
    if (!s.x || !s.y || !s.z || !s.vx || !s.vy || !s.vz || !s.impacto) {
        printf("Erro: sem memoria\n");
        exit(1);
    }
    iniciar(&s, cfg);
    return s;
}

void liberar_sistema(Sistema *s) {
    free(s->x); free(s->y); free(s->z);
    free(s->vx); free(s->vy); free(s->vz);
    free(s->impacto);
}

int colide_par(Sistema *s, int i, int j, float raio, float dt) {
    float rx = s->x[j] - s->x[i];
    float ry = s->y[j] - s->y[i];
    float rz = s->z[j] - s->z[i];
    float soma = 2.0f * raio;
    float r2 = rx * rx + ry * ry + rz * rz;

    if (r2 >= soma * soma) return 0;

    float wx = s->vx[j] - s->vx[i];
    float wy = s->vy[j] - s->vy[i];
    float wz = s->vz[j] - s->vz[i];
    float w2 = wx * wx + wy * wy + wz * wz;
    float rw = rx * wx + ry * wy + rz * wz;

    float t = 0.0f;
    float disc = rw * rw - w2 * (r2 - soma * soma);
    if (w2 > 1e-8f && disc >= 0.0f) {
        t = (rw + sqrtf(disc)) / w2;
        if (t < 0.0f) t = 0.0f;
        if (t > dt) t = dt;
    }

    float cx = rx - wx * t;
    float cy = ry - wy * t;
    float cz = rz - wz * t;
    float d = sqrtf(cx * cx + cy * cy + cz * cz);
    if (d < 1e-6f) return 0;

    float nx = cx / d, ny = cy / d, nz = cz / d;
    float vn = wx * nx + wy * ny + wz * nz;
    if (vn >= 0.0f) return 0;

    s->vx[i] += vn * nx; s->vy[i] += vn * ny; s->vz[i] += vn * nz;
    s->vx[j] -= vn * nx; s->vy[j] -= vn * ny; s->vz[j] -= vn * nz;

    s->x[i] += vn * nx * t; s->y[i] += vn * ny * t; s->z[i] += vn * nz * t;
    s->x[j] -= vn * nx * t; s->y[j] -= vn * ny * t; s->z[j] -= vn * nz * t;

    float falta = soma - d;
    if (falta > 1e-4f) {
        s->x[i] -= nx * falta / 2.0f; s->y[i] -= ny * falta / 2.0f; s->z[i] -= nz * falta / 2.0f;
        s->x[j] += nx * falta / 2.0f; s->y[j] += ny * falta / 2.0f; s->z[j] += nz * falta / 2.0f;
    }

    s->impacto[i] = 1.0f;
    s->impacto[j] = 1.0f;
    return 1;
}

void paredes(Sistema *s, int i, float lim) {
    if (s->x[i] > lim)  { s->x[i] = 2.0f * lim - s->x[i];  s->vx[i] = -fabsf(s->vx[i]); s->impacto[i] = 1.0f; }
    if (s->x[i] < -lim) { s->x[i] = -2.0f * lim - s->x[i]; s->vx[i] =  fabsf(s->vx[i]); s->impacto[i] = 1.0f; }
    if (s->y[i] > lim)  { s->y[i] = 2.0f * lim - s->y[i];  s->vy[i] = -fabsf(s->vy[i]); s->impacto[i] = 1.0f; }
    if (s->y[i] < -lim) { s->y[i] = -2.0f * lim - s->y[i]; s->vy[i] =  fabsf(s->vy[i]); s->impacto[i] = 1.0f; }
    if (s->z[i] > lim)  { s->z[i] = 2.0f * lim - s->z[i];  s->vz[i] = -fabsf(s->vz[i]); s->impacto[i] = 1.0f; }
    if (s->z[i] < -lim) { s->z[i] = -2.0f * lim - s->z[i]; s->vz[i] =  fabsf(s->vz[i]); s->impacto[i] = 1.0f; }
}

int atualizar(Sistema *s, Config cfg) {
    float lim = cfg.caixa - cfg.raio;
    int colisoes = 0;

    for (int i = 0; i < s->n; i++) {
        s->impacto[i] -= cfg.dt * 3.0f;
        if (s->impacto[i] < 0.0f) s->impacto[i] = 0.0f;

        s->x[i] += s->vx[i] * cfg.dt;
        s->y[i] += s->vy[i] * cfg.dt;
        s->z[i] += s->vz[i] * cfg.dt;

        paredes(s, i, lim);
    }

    for (int i = 0; i < s->n; i++)
        for (int j = i + 1; j < s->n; j++)
            colisoes += colide_par(s, i, j, cfg.raio, cfg.dt);

    for (int i = 0; i < s->n; i++)
        paredes(s, i, lim);

    return colisoes;
}

float energia_cinetica(Sistema *s) {
    float e = 0.0f;
    for (int i = 0; i < s->n; i++)
        e += 0.5f * (s->vx[i] * s->vx[i] + s->vy[i] * s->vy[i] + s->vz[i] * s->vz[i]);
    return e;
}

int main(void) {
    srand((unsigned int)time(NULL));
    Config cfg = obter_config();

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(cfg.largura, cfg.altura, "Simulacao de colisoes 3D");
    SetTargetFPS(60);

    Sistema s = criar_sistema(cfg);

    Color base = { 70, 110, 230, 255 };
    Color flash = { 255, 220, 60, 255 };

    Shader shader = LoadShaderFromMemory(vs, fs);
    int loc_view = GetShaderLocation(shader, "viewPos");
    Mesh malha = GenMeshSphere(cfg.raio, 24, 24);
    Material mat = LoadMaterialDefault();
    mat.shader = shader;

    float yaw = 0.8f, pitch = 0.4f;
    float dist = cfg.caixa * 3.2f;
    Vector2 mouse_ant = GetMousePosition();

    Camera3D cam = { 0 };
    cam.up = (Vector3){ 0.0f, 1.0f, 0.0f };
    cam.fovy = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    int pausado = 0;
    int girar = 1;
    int lento = 0;
    int colisoes = 0;

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_SPACE)) pausado = !pausado;
        if (IsKeyPressed(KEY_R)) iniciar(&s, cfg);
        if (IsKeyPressed(KEY_C)) girar = !girar;
        if (IsKeyPressed(KEY_S)) lento = !lento;

        Vector2 mouse = GetMousePosition();
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            yaw -= (mouse.x - mouse_ant.x) * 0.007f;
            pitch += (mouse.y - mouse_ant.y) * 0.007f;
            if (pitch > 1.5f) pitch = 1.5f;
            if (pitch < -1.5f) pitch = -1.5f;
        } else if (girar) {
            yaw += 0.25f * GetFrameTime();
        }
        mouse_ant = mouse;

        dist -= GetMouseWheelMove() * 2.0f;
        if (dist < cfg.caixa * 1.2f) dist = cfg.caixa * 1.2f;
        if (dist > cfg.caixa * 6.0f) dist = cfg.caixa * 6.0f;

        cam.position.x = dist * cosf(pitch) * sinf(yaw);
        cam.position.y = dist * sinf(pitch);
        cam.position.z = dist * cosf(pitch) * cosf(yaw);

        float pos_cam[3] = { cam.position.x, cam.position.y, cam.position.z };
        SetShaderValue(shader, loc_view, pos_cam, SHADER_UNIFORM_VEC3);

        if (!pausado) {
            Config passo = cfg;
            if (lento) passo.dt = cfg.dt * 0.25f;
            colisoes = atualizar(&s, passo);
        }

        BeginDrawing();
            ClearBackground((Color){ 10, 10, 20, 255 });
            DrawRectangleGradientV(0, 0, cfg.largura, cfg.altura, (Color){ 30, 25, 60, 255 }, (Color){ 8, 8, 16, 255 });

            BeginMode3D(cam);
                float L = cfg.caixa;
                int div = 10;
                float passo = 2.0f * L / div;
                for (int k = 0; k <= div; k++) {
                    float p = -L + k * passo;
                    DrawLine3D((Vector3){ p, -L, -L }, (Vector3){ p, -L, L }, (Color){ 90, 70, 150, 160 });
                    DrawLine3D((Vector3){ -L, -L, p }, (Vector3){ L, -L, p }, (Color){ 90, 70, 150, 160 });
                }

                for (int i = 0; i < s.n; i++) {
                    float k = s.impacto[i];
                    mat.maps[MATERIAL_MAP_DIFFUSE].color = (Color){
                        base.r + (flash.r - base.r) * k,
                        base.g + (flash.g - base.g) * k,
                        base.b + (flash.b - base.b) * k,
                        255 };
                    DrawMesh(malha, mat, MatrixTranslate(s.x[i], s.y[i], s.z[i]));
                }

                DrawCubeWires((Vector3){ 0, 0, 0 }, 2 * L, 2 * L, 2 * L, (Color){ 170, 130, 255, 220 });
            EndMode3D();

            DrawText(TextFormat("FPS: %d", GetFPS()), 10, 10, 20, LIME);
            DrawText(TextFormat("Esferas: %d", s.n), 10, 35, 20, WHITE);
            DrawText(TextFormat("Energia cinetica: %.1f", energia_cinetica(&s)), 10, 60, 20, WHITE);
            DrawText(TextFormat("Colisoes no frame: %d", colisoes), 10, 85, 20, WHITE);
            DrawText("Espaco: pausa | S: camera lenta | R: reiniciar | C: girar sozinha | Mouse Scroll: girar e zoom", 10, cfg.altura - 25, 18, GRAY);
        EndDrawing();
    }

    UnloadMesh(malha);
    UnloadMaterial(mat);
    UnloadShader(shader);
    liberar_sistema(&s);
    CloseWindow();
    return 0;
}