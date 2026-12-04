#include <LiquidCrystal.h>

LiquidCrystal lcd(8, 9, 10, 11, 12, 13);

#define clk 2
#define dt 3
#define sw 4
#define buzzer 7


const int rgb1[] = {22, 23, 24};
const int rgb2[] = {25, 26, 27};
const int rgb3[] = {28, 29, 30};
const int rgb4[] = {31, 32, 33};
const int rgb5[] = {34, 35, 36};
const int rgb6[] = {37, 38, 39};


#define sensor1 40
#define sensor2 41
#define sensor3 42
#define sensor4 43
#define sensor5 44
#define sensor6 45


#define NOTE_DS4 311
#define NOTE_E4  330
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_DS5 622
#define NOTE_E5  659

#define REST 0
#define length(v) (sizeof(v) / sizeof(v[0]))


int output[] = {22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39};

int input_pullup[] = {2, 3, 4};

int input[] = {40, 41, 42, 43, 44, 45};

int sens[] = {sensor1, sensor2, sensor3, sensor4, sensor5, sensor6};


int rgbConfig[6][3] = {
  {255, 0, 0},
  {0, 255, 0},
  {0, 0, 255},  
  {255, 255, 0},
  {255, 0, 255},
  {0, 255, 255}  
};


int colors[31];

int colorCant;

int tiempoSecuenciaMs = 500;

int tiempoContrarrelojSeg = 3;

int secCant = 31;

int vidas = 3;

int nivel = 1;

int puntaje = 0;

int modoJuego = 0;

int ledIndicate = 0;

int colorIndicate = 0;


int contador = 0;

int posicion = 0;

int menuActual = 0;

int estadoJuego = 0;


static uint8_t estadoAntes = 0;
static int8_t pasos = 0;


const int8_t estados[16] = // Parte del código del encoder
{
  0,  1, -1,  0,
 -1,  0,  0,  1,
  1,  0,  0, -1,
  0, -1,  1,  0
};


int melodiaAcierto[] = { NOTE_DS4, 8, NOTE_E4, -4, NOTE_FS4, 8, NOTE_G4, -4 };
int melodiaError[] = { NOTE_C5, 8, NOTE_B4, -8, NOTE_E4, 8, NOTE_G4, -8 };
int melodiaFinalizar[] = { NOTE_AS4, 2, NOTE_A4, -16, NOTE_G4, -16, NOTE_E4, -16 };


void toneAcierto() {
  for (int i = 0; i < length(melodiaAcierto); i += 2) {
    if (melodiaAcierto[i] == REST) {
      delay(abs(melodiaAcierto[i + 1]) * 50);
    } else {
      tone(buzzer, melodiaAcierto[i], 150);
      delay(180);
      noTone(buzzer);
    }
  }
}


void toneError() {
  for (int i = 0; i < length(melodiaError); i += 2) {
    if (melodiaError[i] == REST) {
      delay(abs(melodiaError[i + 1]) * 50);
    } else {
      tone(buzzer, melodiaError[i], 150);
      delay(180);
      noTone(buzzer);
    }
  }
}


void toneFinalizar() {
  for (int i = 0; i < length(melodiaFinalizar); i += 2) {
    if (melodiaFinalizar[i] == REST) {
      delay(abs(melodiaFinalizar[i + 1]) * 50);
    } else {
      tone(buzzer, melodiaFinalizar[i], 150);
      delay(180);
      noTone(buzzer);
    }
  }
}


void led1() {

  for(int i = 0; i < (int)length(rgb1); i++) {

    analogWrite(rgb1[i], rgbConfig[0][i]);

  }

  delay(tiempoSecuenciaMs);

  for(int i = 0; i < (int)length(rgb1); i++) {

    analogWrite(rgb1[i], 0);

  }

}

void led2() {

  for(int i = 0; i < (int)length(rgb2); i++) {

    analogWrite(rgb2[i], rgbConfig[1][i]);

  }

  delay(tiempoSecuenciaMs);

  for(int i = 0; i < (int)length(rgb2); i++) {

    analogWrite(rgb2[i], 0);

  }

}

void led3() {

  for(int i = 0; i < (int)length(rgb3); i++) {

    analogWrite(rgb3[i], rgbConfig[2][i]);

  }

  delay(tiempoSecuenciaMs);

  for(int i = 0; i < (int)length(rgb3); i++) {

    analogWrite(rgb3[i], 0);

  }

}

void led4() {

  for(int i = 0; i < (int)length(rgb4); i++) {

    analogWrite(rgb4[i], rgbConfig[3][i]);

  }

  delay(tiempoSecuenciaMs);

  for(int i = 0; i < (int)length(rgb4); i++) {

    analogWrite(rgb4[i], 0);

  }

}

void led5() {

  for(int i = 0; i < (int)length(rgb5); i++) {

    analogWrite(rgb5[i], rgbConfig[4][i]);

  }

  delay(tiempoSecuenciaMs);

  for(int i = 0; i < (int)length(rgb5); i++) {

    analogWrite(rgb5[i], 0);

  }

}

void led6() {

  for(int i = 0; i < (int)length(rgb6); i++) {

    analogWrite(rgb6[i], rgbConfig[5][i]);

  }

  delay(tiempoSecuenciaMs);

  for(int i = 0; i < (int)length(rgb6); i++) {

    analogWrite(rgb6[i], 0);

  }

}



void (*leds[])() = {led1, led2, led3, led4, led5, led6};



void generarSecuencia() {

  colors[colorCant] = random(0, 6);

  colorCant++;

}



void mostrarmenuColores() {

  for(int i = 0; i < colorCant; i++) {

    leds[colors[i]]();

    delay(tiempoSecuenciaMs);

  }

}



void jugar() {

  lcd.setCursor(0,0);

  lcd.print("> Jugar        ");

}



void modo() {

  lcd.setCursor(0,0);

  lcd.print("> Modo Juego   ");

}



void modoNormal() {

  lcd.setCursor(0,0);

  lcd.print("> Normal       ");

}



void modoContrarreloj() {

  lcd.setCursor(0,0);

  lcd.print("> Contrarreloj ");

}

void modoInversa() {

  lcd.setCursor(0,0);

  lcd.print("> Sec. Inversa ");

}

void modoDoble() {

  lcd.setCursor(0,0);

  lcd.print("> Sec. Doble   ");

}



void configuracion() {

  lcd.setCursor(0,0);

  lcd.print("> Configuracion ");

}



void tiempoContrarreloj() {

  lcd.setCursor(0,0);

  lcd.print("> Tiempo de     ");

  lcd.setCursor(0,1);

  lcd.print("  juego         ");

}



void tiempoSecuencia() {

  lcd.setCursor(0,0);

  lcd.print("> Tiempo de     ");

  lcd.setCursor(0,1);

  lcd.print("  secuencia     ");

}



void menuColores() {

  lcd.setCursor(0,0);

  lcd.print("> Colores");

}



void rgb1Show() {

  lcd.setCursor(0,0);

  lcd.print("> RGB: 1");

}

void rgb2Show() {

  lcd.setCursor(0,0);

  lcd.print("> RGB: 2");

}

void rgb3Show() {

  lcd.setCursor(0,0);

  lcd.print("> RGB: 3");

}

void rgb4Show() {

  lcd.setCursor(0,0);

  lcd.print("> RGB: 4");

}

void rgb5Show() {

  lcd.setCursor(0,0);

  lcd.print("> RGB: 5");

}

void rgb6Show() {

  lcd.setCursor(0,0);

  lcd.print("> RGB: 6");

}



void colorRojo() {

  lcd.setCursor(0,0);

  lcd.print("> Rojo");

}



void colorVerde() {

  lcd.setCursor(0,0);

  lcd.print("> Verde");

}



void colorAzul() {

  lcd.setCursor(0,0);

  lcd.print("> Azul");

}



void (*opcionesPrincipal[])() = {jugar, modo, configuracion};

void (*opcionesConfiguracion[])() = {menuColores, tiempoContrarreloj, tiempoSecuencia};

void (*menuRgb[])() = {rgb1Show, rgb2Show, rgb3Show, rgb4Show, rgb5Show, rgb6Show};

void (*tonoColor[])() = {colorRojo, colorVerde, colorAzul};

void (*opcionesModo[])() = {modoNormal, modoContrarreloj, modoInversa, modoDoble};



void pausa() {

  lcd.setCursor(0,0);

  lcd.print("> Pausa         ");

  delay(1000);

  lcd.clear();

}



void reanudar() {

  lcd.setCursor(0,0);

  lcd.print("> Reanudar      ");

}



void salir() {

  lcd.setCursor(0,0);

  lcd.print("> Salir         ");

}



void reiniciar() {

  lcd.setCursor(0,0);

  lcd.print("> Reiniciar     ");

}



void reiniciarStats() {

  colorCant = 0;

  vidas = 3;

  nivel = 1;

  puntaje = 0;

  menuActual = 0;

  estadoJuego = 0;

  contador = 0;

  posicion = 0;

}



void reanudarJuego() {

  lcd.clear();

  estadoJuego = 2;

  stadistics();

}



void salirJuego() {

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print("> Saliendo...");

  reiniciarStats();

  delay(1000);

  opcionesPrincipal[posicion]();

}



void reiniciarJuego() {

  reiniciarStats();

  if (modoJuego == 3) {

    generarSecuencia();

    generarSecuencia();

  } else {

    generarSecuencia();

  }

  estadoJuego = 1;

  lcd.clear();

  lcd.setCursor(0,0);

  lcd.print("> Reiniciando...");

  delay(1000);

  stadistics();

}



void gameover() {

  lcd.clear();

  lcd.setCursor(0,0);

  lcd.print("> Game Over      ");

  reiniciarStats();

  delay(1500);

  opcionesPrincipal[posicion]();

}



void (*opcionesPausa[])() = {reanudar, salir, reiniciar};



void stadistics() {

  lcd.clear();

  lcd.setCursor(0, 0);

  lcd.print("Niv:");

  lcd.print(nivel);

  lcd.print(" Pts:");

  lcd.print(puntaje);

  lcd.setCursor(0, 1);

  lcd.print("Vidas:");

  lcd.print(vidas);

  if(modoJuego == 1) {

    lcd.setCursor(9,1);

    lcd.print("T:");

    lcd.print(tiempoContrarrelojSeg);

    lcd.print("s");

  }

}



boolean swInput() {

  if(digitalRead(sw) == LOW) {

    while (digitalRead(sw) == LOW) {

      delay(20);

    }

    return true;

  }

  return false;

}



void checkLives() {

  toneError();

  if (vidas <= 0) {

    toneFinalizar();

    gameover();

  }

}



int touchInput() {

  unsigned long tiempoInicio = millis();

  int tiempoLimite = (modoJuego == 1) ? (tiempoContrarrelojSeg * 1000) : 0;

  int tiempoUltimo = -1;



  while (true) {

    if (modoJuego == 1) {

      unsigned long tiempoTranscurrido = millis() - tiempoInicio;



      if (tiempoTranscurrido > tiempoLimite) {

        return -1;

      }



      int tiempoRestante = (tiempoLimite - tiempoTranscurrido) / 1000;



      if (tiempoRestante != tiempoUltimo) {

        tiempoUltimo = tiempoRestante;

        lcd.setCursor(9, 1);

        lcd.print("T:");

        lcd.print(tiempoRestante + 1);

        lcd.print("s   ");

      }

    }

    if (swInput()) {

      return -2;

    }



    for (int i = 0; i < (int)length(sens); i++) {

      if (digitalRead(sens[i]) == HIGH) {

        delay(30);

        while (digitalRead(sens[i]) == HIGH) {

          delay(30);

        }

        return i;

      }

    }

  }

}



int actualizarSeleccion(int opcion, int maxOpcion) {

  if (opcion > maxOpcion) {

    contador = 0;

  }

  else if (opcion < 0) {

    contador = maxOpcion;

  }

  else {

    contador = opcion;

  }

  posicion = contador;

  return posicion;

}



void mostrarValorPersonalizado(int valor, char* etiqueta) {

  lcd.setCursor(0, 1);

  lcd.print(etiqueta);

  lcd.print(valor);

  lcd.print("    ");

}



void encoder(void (*lista[])()) {
uint8_t estadoPines = (digitalRead(clk) << 1) | digitalRead(dt);

  uint8_t tablaIndice = ((estadoAntes << 2) | estadoPines) & 0x0F;

  int8_t direccion = estados[tablaIndice];

  int opciones = (int)length(opcionesPrincipal) - 1;



  if (menuActual == 1) {

    opciones = (int)length(opcionesModo) - 1;

  }

  if (menuActual == 2) {

    opciones = (int)length(opcionesPausa) - 1;

  }

  if (menuActual == 3) {

    opciones = (int)length(opcionesConfiguracion) - 1;

  }

  if (menuActual == 4) {

    opciones = (int)length(menuRgb) - 1;

  }

  if (menuActual == 5) {

    opciones = (int)length(tonoColor) - 1;

  }



  if (direccion != 0) {

    pasos += direccion;

    if (pasos >= 4) {

      contador++;

      pasos = 0;

      lcd.clear();

      lista[actualizarSeleccion(contador, opciones)]();

    }

    else if (pasos <= -4) {

      contador--;

      pasos = 0;

      lcd.clear();

      lista[actualizarSeleccion(contador, opciones)]();

    }

  }

  estadoAntes = estadoPines;

}



void encoderValorRango(int &valor, int minVal, int maxVal, int paso, char* etiqueta) {

  uint8_t estadoPines = (digitalRead(clk) << 1) | digitalRead(dt);

  uint8_t tablaIndice = ((estadoAntes << 2) | estadoPines) & 0x0F;

  int8_t direccion = estados[tablaIndice];



  if (direccion != 0) {

    pasos += direccion;

    if (pasos >= 4) {

      valor += paso;

      pasos = 0;

      if (valor > maxVal) valor = maxVal;

      mostrarValorPersonalizado(valor, etiqueta);

    } else if (pasos <= -4) {

      valor -= paso;

      pasos = 0;

      if (valor < minVal) valor = minVal;

      mostrarValorPersonalizado(valor, etiqueta);

    }

  }

  estadoAntes = estadoPines;

}



void setup() {

  for(int i = 0; i < (int)length(input_pullup); i++) {

    pinMode(input_pullup[i], INPUT_PULLUP);

  }

  for(int i = 0; i < (int)length(output); i++) {

    pinMode(output[i], OUTPUT);

  }

  for(int i = 0; i < (int)length(input); i++) {

    pinMode(input[i], INPUT);

  }



  estadoAntes = (digitalRead(clk) << 1) | digitalRead(dt);

  lcd.begin(16,2);

  randomSeed(analogRead(A0));

  opcionesPrincipal[posicion]();

}



void cambiarMenu(int nuevoMenu, void (*primeraOpcion)()) {

  menuActual = nuevoMenu;

  contador = 0;

  posicion = 0;

  lcd.clear();

  primeraOpcion();

}



void iniciarPartida() {

  reiniciarStats();

  generarSecuencia();

  if (modoJuego == 3) {

    generarSecuencia();

  }

  lcd.clear();

  stadistics();

  estadoJuego = 1;

}



void entrarPausa() {

  estadoJuego = 3;

  lcd.clear();

  pausa();

  cambiarMenu(2, opcionesPausa[0]);

}



void registrarFallo(char* mensaje) {

  vidas--;

  lcd.clear();

  if (mensaje != nullptr) {

    lcd.setCursor(0, 0);

    lcd.print(mensaje);

  } else {

    stadistics();

  }

  delay(1000);

  checkLives();

  if (estadoJuego != 0) {

    estadoJuego = 1;

  }

}



void avanzarNivel() {

  if (colorCant < secCant) {

    toneAcierto();

    nivel += 1;

    puntaje += 10;

    generarSecuencia();

    if (modoJuego == 3) {

      generarSecuencia();

    }

  }

  estadoJuego = 1;

}



void gestionarMenus() {

  if (menuActual == 0) // menu principal

  {

    encoder(opcionesPrincipal);

    if (swInput()) {

      if (posicion == 0) {

        iniciarPartida();

      }

      else if (posicion == 1) {

        cambiarMenu(1, opcionesModo[0]);

      }

      else if (posicion == 2) {

        cambiarMenu(3, opcionesConfiguracion[0]);

      }

    }

  }

  else if (menuActual == 1) // menú de modos

  {

    encoder(opcionesModo);

    if (swInput()) {

      modoJuego = posicion;

      cambiarMenu(0, opcionesPrincipal[0]);

    }

  }

  else if (menuActual == 3) // menú de configuración

  {

    encoder(opcionesConfiguracion);

    if (swInput()) {

      if (posicion == 0) {

        cambiarMenu(4, menuRgb[0]); // seleccionar RGB

      }

      else if (posicion == 1) {

        menuActual = 7;

        lcd.clear();

        tiempoContrarreloj();

        mostrarValorPersonalizado(tiempoContrarrelojSeg, "Seg: ");

      }

      else if (posicion == 2) {

        menuActual = 8;

        lcd.clear();

        tiempoSecuencia();

        mostrarValorPersonalizado(tiempoSecuenciaMs, "ms: ");

      }

    }

  }

  else if (menuActual == 4) // menu de leds

  {

    encoder(menuRgb);

    if (swInput()) {

      ledIndicate = posicion;

      cambiarMenu(5, tonoColor[0]);

    }

  }

  else if (menuActual == 5) // menu de colores

  {

    encoder(tonoColor);

    if (swInput()) {

      colorIndicate = posicion;

      menuActual = 6;

      contador = 0;

      posicion = 0;

      lcd.clear();

      tonoColor[colorIndicate]();

      mostrarValorPersonalizado(rgbConfig[ledIndicate][colorIndicate], "Valor: ");

    }

  }

  else if (menuActual == 6) // ajustar valor rgb

  {

    encoderValorRango(rgbConfig[ledIndicate][colorIndicate], 0, 255, 1, "Valor: ");

    if (swInput()) {

      cambiarMenu(0, opcionesPrincipal[0]);

    }

  }

  else if (menuActual == 7) // ajustar tiempo contrarreloj

  {

    encoderValorRango(tiempoContrarrelojSeg, 1, 30, 1, "Seg: ");

    if (swInput()) {

      cambiarMenu(0, opcionesPrincipal[0]);

    }

  }

  else if (menuActual == 8) // ajustar tiempo de secuencia

  {

    encoderValorRango(tiempoSecuenciaMs, 100, 2000, 100, "ms: ");

    if (swInput()) {

      cambiarMenu(0, opcionesPrincipal[0]);

    }

  }

}



void turnoJugador() {

  for (int i = 0; i < colorCant; i++) {

    int indice = (modoJuego == 2) ? (colorCant - 1 - i) : i;

    int touchIn = touchInput();



    if (touchIn == -2) {

      entrarPausa();

      return;

    }



    if (touchIn == -1) {

      registrarFallo("Tiempo Agotado!");

      return;

    }



    leds[touchIn]();



    if (touchIn != colors[indice]) {

      registrarFallo(nullptr);

      return;

    }

  }



  avanzarNivel();

}



void gestionarPausa() {

  encoder(opcionesPausa);

  if (swInput()) {

    menuActual = 0;

    if (posicion == 0) {

      reanudarJuego();

    } else if (posicion == 1) {

      salirJuego();

    } else if (posicion == 2) {

      reiniciarJuego();

    }

  }

}



void loop() {

  switch (estadoJuego) {

    case 0: // Menús

      gestionarMenus();

      break;



    case 1: // Mostrar secuencia

      delay(1000);

      stadistics();

      mostrarmenuColores();

      estadoJuego = 2;

      break;



    case 2: // Turno del jugador

      turnoJugador();

      break;



    case 3: // Menú de pausa

      gestionarPausa();

      break;

  }

}

