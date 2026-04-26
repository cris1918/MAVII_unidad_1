#ifndef NDEBUG
#include <vld.h>
#endif

#include "raylib.h"
#include <box2d.h>
#include <vector>

#include "Ground.h"
#include "PhysicsBox.h"

const float SCALE = 30.0f; // Escala para conversión de píxeles a metros y que los objetos no se perciban como gigantes

int main(void)
{
    const int screenWidth = 1000;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "MAVI II - Unidad 1");
    SetTargetFPS(60);

    Color fondo = RAYWHITE;
    Color sueloColor = DARKBROWN;

    // Mundo físico
    b2Vec2 gravity(0.0f, 9.8f);
    b2World world(gravity);

    // Suelo estático con sus parámetros
    Ground* ground = new Ground(world, screenWidth/2.0f, screenHeight - 40.0f, (float)screenWidth, 80.0f, SCALE, sueloColor);
    
    // Contenedor para cajas dinámicas
    std::vector<PhysicsBox*> boxes;

    // Contenedor de colores para las cajas
    std::vector<Color> paleta = { SKYBLUE, RED, GOLD, LIME, VIOLET, ORANGE, PINK };
    int colorIndex = 0;
    Color colorActual = paleta[0];

    float currentRotation = 0.0f; // Para guardar el ángulo acumulado (para luego dibujarlo antes de instanciarlo)

    while (!WindowShouldClose()) {
        currentRotation += GetMouseWheelMove() * 5.0f; // Acá guardo la rotación actual según cuanto gire la rueda del mouse

        // Cambiamos de color con el click derecho (itero la paleta de colores)
        if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
            colorIndex = (colorIndex + 1) % paleta.size(); // Paso al siguiente y vuelvo si llego al final
            colorActual = paleta[colorIndex];
        }

        // Instanciamos cajas (con sus parámetros) haciendo click en la pantalla (push_back)
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 mPos = GetMousePosition();
            if (mPos.y < screenHeight - 75) { // Área de creación de cajas
                boxes.push_back(new PhysicsBox(world, mPos.x, mPos.y, 50, 50, SCALE, currentRotation, colorActual));
            }
        }

        // Avanzar simulación
        world.Step(1.0f / 60.0f, 8, 3);

        BeginDrawing();
        ClearBackground(fondo);

        // Dibujamos el suelo
        ground->Draw();

        // Para dibujar todas las cajas que instanciemos (recorro el vector)
        for (auto box : boxes) {
            box->Draw();
        }

        // Previsualización antes de hacer click
        Vector2 mPos = GetMousePosition(); // Dónde se va a dibujar
        Rectangle rect = { mPos.x, mPos.y, 45, 45 }; // Tamaño levemente más pequeña
        Vector2 origin = { 22.5f, 22.5f }; // centro de la caja
        DrawRectanglePro(rect, origin, currentRotation, Fade(colorActual, 0.35f));

        DrawText("RUEDITA: ROTAR           |           CLICK IZQ: CREAR           |           CLICK DER: COLOR", 40, 10, 20, DARKGRAY);

        EndDrawing();
    }

    // Otra vez recorro el vector para borrar las cajas
    for (auto box : boxes) { delete box; }
    boxes.clear();

    delete ground; // Borro el suelo

    CloseWindow();
    return 0;
}