#include <stdio.h> // Incluye la librería estándar de entrada/salida de C (necesaria para printf)
#include "raylib.h"  // Incluye la librería principal de Raylib para gráficos y juegos

// Definición manual del color LIGHTBLUE para evitar problemas de macros
// Color LIGHTBLUE: (173, 216, 230, 255) en RGBa
const Color CUSTOM_LIGHTBLUE = { 173, 216, 230, 255 }; // Define un color azul claro personalizado para el efecto 'hover'

// --- CONSTANTES DE PANTALLA (Tamaño inicial de la ventana) ---
const int INITIAL_SCREEN_WIDTH = 800; // Ancho inicial de la ventana
const int INITIAL_SCREEN_HEIGHT = 450; // Alto inicial de la ventana
const int BUTTON_WIDTH = 300; // Ancho estándar de los botones del menú
const int BUTTON_HEIGHT = 50; // Alto estándar de los botones del menú
const int CONFIRM_BUTTON_WIDTH = 100; // Ancho más pequeño para los botones SI/NO en la confirmación

// --- VARIABLES GLOBALES DE ESTADO ---
// op (Operation): 0=Menu, 1=Nueva Partida, 2=Cargar Partida, 3=Salir, 4=Confirmacion Salir (máquina de estados)
int op = 0; // Variable que guarda el estado actual del juego (inicia en el menú)
int repetir = 1; // Bandera para controlar el bucle principal (1=ejecutar, 0=salir)

// --- FUNCIONES DE LÓGICA DE JUEGO ---

/**
 * @brief Función para simular la "pausa" y volver al menú.
 * Espera un click del ratón o la tecla Enter.
 */
void pausar_y_limpiar() {
    // Comprueba si se ha presionado el botón izquierdo del ratón o la tecla Enter
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) || IsKeyPressed(KEY_ENTER)) {
        op = 0; // Si se presiona, cambia el estado a 0 (Menú principal)
    }
}

/**
 * @brief Dibuja el menú principal, incluyendo el título y los botones, centrándolos dinámicamente.
 * @param mousePoint Posición actual del ratón para detectar hover.
 * @param buttonBounds Arreglo de rectángulos que definen el área de los botones.
 * @param menuBackground Textura de fondo (ya sea cargada o generada).
 */
void imprimirmenu(Vector2 mousePoint, Rectangle buttonBounds[3], Texture2D menuBackground) {
    int currentScreenWidth = GetScreenWidth(); // Obtiene el ancho actual de la ventana para centrado dinámico
    int currentScreenHeight = GetScreenHeight(); // Obtiene el alto actual de la ventana

    // 1. DIBUJAR LA IMAGEN DE FONDO
    // La imagen se escala para ajustarse al tamaño actual de la ventana
    DrawTexturePro(menuBackground, // Textura a dibujar
        (Rectangle) {
        0.0f, 0.0f, (float)menuBackground.width, (float)menuBackground.height
    }, // Fuente: área completa de la textura original
        (Rectangle) {
        0.0f, 0.0f, (float)currentScreenWidth, (float)currentScreenHeight
    }, // Destino: escalar al tamaño actual de la ventana
        (Vector2) {
        0.0f, 0.0f
    }, 0.0f, WHITE); // Origen (esquina superior izquierda), sin rotación, color de tinte normal

    // Título Centrado Dinámicamente
    const char* titleText = "==========ISLAS EN GUERRA=========="; // Texto del título
    int fontSize = 40; // Tamaño de la fuente del título
    int titleWidth = MeasureText(titleText, fontSize); // Calcula el ancho en píxeles del texto del título

    DrawText(titleText,
        (currentScreenWidth - titleWidth) / 2, // Posición X (Centrado Horizontal)
        50, // Posición Y fija
        fontSize, YELLOW); // Tamaño y color del texto (Amarillo)

    const char* textos[] = { "Nueva partida", "Cargar partida", "Salir" }; // Textos para los botones

    // Dibujo de los botones
    for (int i = 0; i < 3; i++) { // Itera sobre los 3 botones del menú
        Color btnColor = SKYBLUE; // Color de botón por defecto (Azul Celeste)
        // Detectar si el ratón está sobre el botón (hover)
        if (CheckCollisionPointRec(mousePoint, buttonBounds[i])) { // Comprueba si el puntero del ratón está sobre el botón actual
            btnColor = CUSTOM_LIGHTBLUE; // Cambia el color si hay hover
        }

        // Dibuja el rectángulo del botón
        DrawRectangle(
            (int)buttonBounds[i].x, // Posición X del rectángulo
            (int)buttonBounds[i].y, // Posición Y del rectángulo
            (int)buttonBounds[i].width, // Ancho del rectángulo
            (int)buttonBounds[i].height, // Alto del rectángulo
            btnColor); // Color del botón (SKYBLUE o CUSTOM_LIGHTBLUE)

        // Texto del botón centrado horizontalmente dentro del botón
        int textX = (int)buttonBounds[i].x + (BUTTON_WIDTH - MeasureText(textos[i], 20)) / 2; // Calcula la posición X para centrar el texto
        int textY = (int)buttonBounds[i].y + (BUTTON_HEIGHT - 20) / 2; // Calcula la posición Y para centrar el texto

        DrawText(textos[i], textX, textY, 20, BLACK); // Dibuja el texto del botón en color Negro
    }
}

int main() {
    // 1. Configuramos la ventana para que sea ajustable (resizable)
    SetConfigFlags(FLAG_WINDOW_RESIZABLE); // Establece la bandera para que la ventana pueda redimensionarse
    InitWindow(INITIAL_SCREEN_WIDTH, INITIAL_SCREEN_HEIGHT, "ISLAS EN GUERRA - Menu Raylib C"); // Inicializa la ventana con título y tamaño inicial
    SetTargetFPS(60); // Limita la tasa de fotogramas por segundo a 60

    // --- INICIO: CÓDIGO PARA CARGAR LA IMAGEN DE FONDO ---
    // NOTA: Asegúrate de que la ruta de la imagen sea correcta en tu proyecto
    Texture2D menuBackground = LoadTexture("imagenmenu/imangendelmenu.png"); // Intenta cargar la textura

    // Manejo de errores en C con printf()
    if (menuBackground.id == 0) { // Si la carga falló (id de textura es 0)
        printf("ERROR: No se pudo cargar la imagen de fondo en 'imagenmenu/imangendelmenu.png'. Usando color sólido.\n"); // Notifica el error en consola
        // Crea una textura simple de respaldo para evitar fallos
        Image fallback = GenImageColor(INITIAL_SCREEN_WIDTH, INITIAL_SCREEN_HEIGHT, DARKBLUE); // Genera una imagen de color azul oscuro
        menuBackground = LoadTextureFromImage(fallback); // Convierte la imagen en textura
        UnloadImage(fallback); // Libera la memoria de la imagen temporal
    }
    // --- FIN: CÓDIGO PARA CARGAR LA IMAGEN DE FONDO ---


    // --- BUCLE PRINCIPAL DE JUEGO ---
    while (!WindowShouldClose() && repetir) { // Bucle principal: se ejecuta mientras la ventana no se cierre y 'repetir' sea 1

        // 1. LÓGICA DEL JUEGO (Manejo de entradas y cálculo de posiciones dinámicas)
        Vector2 mousePoint = GetMousePosition(); // Obtiene las coordenadas (x, y) del ratón
        int currentScreenWidth = GetScreenWidth(); // Obtiene el ancho actual de la ventana

        // 1.1. Definición de las áreas de los botones del menú principal (se recalculan cada frame para centrado)
        Rectangle buttonBounds[3]; // Arreglo de 3 rectángulos para los botones
        for (int i = 0; i < 3; i++) { // Bucle para calcular la posición de cada botón
            // Se usa la inicialización compuesta de C para las estructuras (Raylib)
            buttonBounds[i] = (Rectangle){
                (float)currentScreenWidth / 2.0f - (float)BUTTON_WIDTH / 2.0f, // Centrado X dinámico
                150.0f + (float)i * ((float)BUTTON_HEIGHT + 20.0f),       // Posición Y, separando cada botón 20 píxeles
                (float)BUTTON_WIDTH, // Ancho
                (float)BUTTON_HEIGHT // Alto
            };
        }

        // 1.2. Definición de las áreas de los botones SI y NO (para la confirmación)
        // Se usa la inicialización compuesta de C para las estructuras
        Rectangle yesButton = (Rectangle){
            (float)currentScreenWidth / 2.0f - CONFIRM_BUTTON_WIDTH - 20.0f, // Botón 'SÍ': situado a la izquierda del centro
            250.0f, // Posición Y
            (float)CONFIRM_BUTTON_WIDTH, // Ancho
            (float)BUTTON_HEIGHT // Alto
        };
        // Se usa la inicialización compuesta de C para las estructuras
        Rectangle noButton = (Rectangle){
            (float)currentScreenWidth / 2.0f + 20.0f, // Botón 'NO': situado a la derecha del centro
            250.0f, // Posición Y
            (float)CONFIRM_BUTTON_WIDTH, // Ancho
            (float)BUTTON_HEIGHT // Alto
        };


        // Lógica de interacción de los botones del menú principal (op == 0)
        if (op == 0) { // Si estamos en el menú principal
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) { // Detecta el clic del ratón
                for (int i = 0; i < 3; i++) { // Itera sobre los botones
                    if (CheckCollisionPointRec(mousePoint, buttonBounds[i])) { // Si el clic cae dentro de un botón
                        op = i + 1; // Cambia el estado (op=1, 2, o 3)
                        break; // Sale del bucle para evitar procesar otros botones
                    }
                }
            }
        }

        // Lógica de interacción de los botones SI/NO (op == 4)
        if (op == 4 && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) { // Si estamos en confirmación y se hizo clic
            // Clic en el botón "Sí"
            if (CheckCollisionPointRec(mousePoint, yesButton)) { // Si se hizo clic en 'SÍ'
                repetir = 0; // Establece la bandera de salida a 0
            }
            // Clic en el botón "No"
            else if (CheckCollisionPointRec(mousePoint, noButton)) { // Si se hizo clic en 'NO'
                op = 0; // Vuelve al estado de Menú principal
            }
        }


        // 2. DIBUJO (Rendering)
        BeginDrawing(); // Inicia el bloque de dibujo
        ClearBackground(RAYWHITE); // Limpia la pantalla con color blanco (fondo para las pantallas de pausa)

        // El switch dibuja la pantalla actual según el estado (op)
        switch (op) {
        case 0: // MENU PRINCIPAL
            imprimirmenu(mousePoint, buttonBounds, menuBackground); // Dibuja el menú
            break;
        case 1: // NUEVA PARTIDA (Pantalla de simulación)
        { // Bloque para definir el ámbito de las variables locales
            const char* text1 = "Nueva partida.";
            const char* text2 = "(Click o Enter para volver al menú)";

            DrawText(text1, (currentScreenWidth - MeasureText(text1, 30)) / 2, 200, 30, BLACK); // Mensaje principal centrado
            DrawText(text2, (currentScreenWidth - MeasureText(text2, 20)) / 2, 250, 20, GRAY); // Instrucción de retorno
            pausar_y_limpiar(); // Espera la entrada para volver al menú
        }
        break;
        case 2: // CARGAR PARTIDA (Pantalla de simulación)
        { // Bloque para definir el ámbito de las variables locales
            const char* text1 = "Continuar partida.";
            const char* text2 = "(Click o Enter para volver al menú)";

            DrawText(text1, (currentScreenWidth - MeasureText(text1, 30)) / 2, 200, 30, BLACK); // Mensaje principal centrado
            DrawText(text2, (currentScreenWidth - MeasureText(text2, 20)) / 2, 250, 20, GRAY); // Instrucción de retorno
            pausar_y_limpiar(); // Espera la entrada para volver al menú
        }
        break;
        case 3: // SALIR (Pasa al estado de confirmación)
            op = 4; // Cambia el estado para que se dibuje la pantalla de confirmación
            break;
        case 4: // CONFIRMACIÓN DE SALIDA (Dibuja botones SI/NO)
        { // Bloque para definir el ámbito de las variables locales
            const char* confirmationText = "¿Estás seguro que deseas salir?";

            DrawText(confirmationText,
                (currentScreenWidth - MeasureText(confirmationText, 30)) / 2, // Centrado Horizontal
                150, 30, DARKGRAY); // Dibuja la pregunta de confirmación

            // Lógica y dibujo del botón "SÍ"
            Color yesColor = SKYBLUE; // Color inicial
            if (CheckCollisionPointRec(mousePoint, yesButton)) yesColor = CUSTOM_LIGHTBLUE; // Aplica hover

            DrawRectangle(
                (int)yesButton.x, (int)yesButton.y,
                (int)yesButton.width, (int)yesButton.height,
                yesColor); // Dibuja el rectángulo 'SÍ'

            const char* yesText = "SÍ";
            DrawText(yesText,
                (int)yesButton.x + (CONFIRM_BUTTON_WIDTH - MeasureText(yesText, 20)) / 2, // Centra el texto 'SÍ'
                (int)yesButton.y + (BUTTON_HEIGHT - 20) / 2,
                20, BLACK);

            // Lógica y dibujo del botón "NO"
            Color noColor = SKYBLUE; // Color inicial
            if (CheckCollisionPointRec(mousePoint, noButton)) noColor = CUSTOM_LIGHTBLUE; // Aplica hover

            DrawRectangle(
                (int)noButton.x, (int)noButton.y,
                (int)noButton.width, (int)noButton.height,
                noColor); // Dibuja el rectángulo 'NO'

            const char* noText = "NO";
            DrawText(noText,
                (int)noButton.x + (CONFIRM_BUTTON_WIDTH - MeasureText(noText, 20)) / 2, // Centra el texto 'NO'
                (int)noButton.y + (BUTTON_HEIGHT - 20) / 2,
                20, BLACK);
        }
        break;
        default: // Cualquier otro estado no manejado
            op = 0; // Vuelve por seguridad al menú principal
            break;
        }

        EndDrawing(); // Finaliza el bloque de dibujo y muestra el frame
    }

    // Cierre de la ventana y liberación de recursos
    UnloadTexture(menuBackground); // Libera la memoria de la textura cargada
    CloseWindow(); // Cierra la ventana y limpia Raylib
    return 0; // El programa termina con éxito
}