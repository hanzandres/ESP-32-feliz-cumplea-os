#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h> 

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Pines I2C para el ESP32-C3 Mini
#define I2C_SDA 8
#define I2C_SCL 9

// PIN DEL BUZZER
#define BUZZER_PIN 3 

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ==========================================
// 1. IMAGEN DE TOKITO (BITMAP)
// ==========================================
#define TOKITO_WIDTH 64
#define TOKITO_HEIGHT 64

const unsigned char PROGMEM tokito_bmp[] = {
  0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x07, 0xff, 0xff, 0xff, 
  0xff, 0xff, 0xf8, 0x00, 0x01, 0xff, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00, 0x00, 0x7f, 0xff, 0xff, 
  0xff, 0xff, 0xc0, 0x00, 0x00, 0x3f, 0xff, 0xff, 0xff, 0xff, 0x80, 0x00, 0x00, 0x1f, 0xff, 0xff, 
  0xff, 0xff, 0x00, 0x00, 0x00, 0x0f, 0xff, 0xff, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 
  0xff, 0xfe, 0x00, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xfc, 0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 
  0xff, 0xfc, 0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0xff, 0xf8, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 
  0xff, 0xf8, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 0xff, 0xf8, 0x00, 0x00, 0x00, 0x01, 0xff, 0xff, 
  0xff, 0xf0, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xf0, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 
  0xff, 0xf0, 0x00, 0x10, 0x00, 0x00, 0x7f, 0xff, 0xff, 0xf0, 0x00, 0x18, 0x00, 0x00, 0x3f, 0xff, 
  0xff, 0xe0, 0x00, 0x1c, 0x01, 0x00, 0x1f, 0xff, 0xff, 0xc0, 0x01, 0x1f, 0x01, 0x00, 0x1f, 0xff, 
  0xff, 0x80, 0x01, 0x8f, 0x83, 0x10, 0x3f, 0xff, 0xff, 0x00, 0x01, 0xc7, 0xc2, 0x24, 0x3f, 0xff, 
  0xff, 0x00, 0x01, 0xff, 0xe6, 0x7c, 0x3f, 0xff, 0xff, 0x00, 0x03, 0xff, 0xed, 0xfc, 0x7f, 0xff, 
  0xff, 0x01, 0x03, 0xff, 0xdf, 0xfc, 0x7f, 0xff, 0xff, 0x03, 0x03, 0xff, 0xff, 0xf8, 0x3f, 0xff, 
  0xff, 0x02, 0x03, 0xc7, 0xff, 0xf8, 0x1f, 0xff, 0xff, 0x03, 0x03, 0x03, 0xfc, 0x18, 0x1f, 0xff, 
  0xff, 0x03, 0x00, 0xff, 0xff, 0xf4, 0x1f, 0xff, 0xff, 0x03, 0x01, 0xff, 0xff, 0xf4, 0x1f, 0xff, 
  0xff, 0x03, 0x81, 0xff, 0xff, 0xf8, 0x1f, 0xff, 0xff, 0x01, 0x81, 0xff, 0xff, 0xf8, 0x1f, 0xff, 
  0xfe, 0x00, 0x81, 0xff, 0xff, 0xf0, 0x1f, 0xff, 0xfe, 0x00, 0x01, 0xff, 0xff, 0xe0, 0x1f, 0xff, 
  0xfe, 0x00, 0x01, 0xff, 0xff, 0xe0, 0x1f, 0xff, 0xfe, 0x00, 0x00, 0xff, 0xff, 0xc0, 0x1f, 0xff, 
  0xfe, 0x00, 0x00, 0xfe, 0xef, 0x80, 0x1f, 0xff, 0xfe, 0x00, 0x00, 0xff, 0xff, 0x80, 0x1f, 0xff, 
  0xfe, 0x00, 0x00, 0xff, 0xff, 0x00, 0x1f, 0xff, 0xfe, 0x00, 0x00, 0xdf, 0xfd, 0x00, 0x1f, 0xff, 
  0xfe, 0x00, 0x00, 0xff, 0xf9, 0x00, 0x1f, 0xff, 0xfc, 0x00, 0x00, 0xff, 0xee, 0x00, 0x1f, 0xff, 
  0xfc, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x1f, 0xff, 0xfc, 0x00, 0x00, 0x01, 0xc0, 0x00, 0x1f, 0xff, 
  0xfc, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x0f, 0xff, 0xfc, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x0f, 0xff, 
  0xfc, 0x00, 0x00, 0x00, 0x80, 0x00, 0x0f, 0xff, 0xfc, 0x00, 0x00, 0x00, 0x80, 0x00, 0x07, 0xff, 
  0xfc, 0x00, 0x00, 0x3e, 0x0d, 0xf0, 0x07, 0xff, 0xfc, 0x00, 0x00, 0x7f, 0x9f, 0xf8, 0x03, 0xff, 
  0xfc, 0x00, 0x00, 0xff, 0xcf, 0xfc, 0x03, 0xff, 0xfc, 0x00, 0x00, 0x7e, 0xc7, 0xfe, 0x01, 0xff, 
  0xfc, 0x00, 0x00, 0x7f, 0x47, 0xfe, 0x01, 0xff, 0xfc, 0x00, 0x00, 0x3f, 0x07, 0xfc, 0x00, 0xff, 
  0xfe, 0x00, 0x00, 0x07, 0x05, 0xf8, 0x00, 0x7f, 0xfc, 0x00, 0x00, 0x00, 0x01, 0xe0, 0x00, 0x3f, 
  0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 
  0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0xf8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 
  0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0f, 
  0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1f 
};
// ==========================================
// VARIABLES DE LA MÚSICA
// ==========================================
bool musicaActiva = false;
unsigned long ultimoTono = 0;
int notaActual = 0;
const int totalNotas = 25;

// Melodía de "Feliz Cumpleaños"
int notasCumple[] = { 262, 262, 294, 262, 349, 330, 262, 262, 294, 262, 392, 349, 262, 262, 523, 440, 349, 330, 294, 466, 466, 440, 349, 392, 349 };
int duracionNotas[] = { 200, 200, 400, 400, 400, 800, 200, 200, 400, 400, 400, 800, 200, 200, 400, 400, 400, 400, 400, 200, 200, 400, 400, 400, 1000 };

void setup() {
  Wire.begin(I2C_SDA, I2C_SCL);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for(;;); 
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(false); 
  
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  detenerMusica();

  // 1. Carga
  pantallaDeCarga();
  pausaConMusica(1000);
  transicionCortina();

  // 2. Sobre de Carta
  animacionCartaAmor();

  // 3. Máquina de Escribir
  String poema = "Hola nina...\n\nQueria hacerte\nalgo unico, \nhecho con mis\npropias manos.\n\nTe amo.\nEspero que te guste";
  maquinaDeEscribir(poema, 70); 
  pausaConMusica(3000);
  transicionDisolvencia();

  // 4. Tokito Muichiro
  display.clearDisplay();
  display.drawBitmap(32, 0, tokito_bmp, TOKITO_WIDTH, TOKITO_HEIGHT, SSD1306_WHITE);
  display.display();
  pausaConMusica(4000); 

  // 5. Día y Noche
  animacionDiaNoche();

  // 6. Flecha de Cupido
  flechaDeAmor();

  // 7. Corazones
  latidoCorazon(4); 
  textoLatiendo("Te amo", 5); 
  textoRebotando("Feliz Cumple!", 4000);
  fantasmitaVolador();
  corazonFlotante();

  // ==================================================
  // MÚSICA ON
  // ==================================================
  iniciarMusica();

  // 8. Cumpleaños y MJ
  felizCumpleanosAnimado(3000); 
  michaelJacksonMoonwalk();
  pausaConMusica(500);
  michaelJacksonLean();
  pausaConMusica(1000);

  // --- LAS 5 NUEVAS ANIMACIONES EXTREMAS ---
  lluviaDigital();
  pausaConMusica(1000);
  
  pacmanEnamorado();
  pausaConMusica(1000);
  
  saltoHiperespacial();
  pausaConMusica(1000);
  
  fuegosArtificiales();
  pausaConMusica(1000);
  
  munequitosAmor();
  pausaConMusica(1000);

  // 9. El Pastel Final
  for(int i = 0; i < 8; i++) {
    dibujarPastel(true);
    pausaConMusica(400);
    dibujarPastel(false);
    pausaConMusica(400);
  }
  pausaConMusica(1000);
// ESCENA 14: Los Créditos
   String misTextos[11] = {
    "Mi Nina...", 
    "Eres la persona mas",
    "Importante para mi.",
    "Algun dia entenderas",
    "Lo valioso que es esto.",
    "Y lo que nadien hara",
    "Por ti, te abrazo",
    "ala distancia pq",
    "Tenerte en mis brazos",
    "siempre ahnelo",
    "Te amo y sonrie.."
  };
  creditosScroll(misTextos, 11);
  
  detenerMusica();
  pausaConMusica(4000); 
}

// ==========================================
// EL MOTOR DE MÚSICA MULTITAREA
// ==========================================

void iniciarMusica() {
  musicaActiva = true;
  notaActual = 0;
  ultimoTono = millis();
  tone(BUZZER_PIN, notasCumple[notaActual]);
}

void detenerMusica() {
  musicaActiva = false;
  noTone(BUZZER_PIN);
}

void pausaConMusica(unsigned long ms) {
  unsigned long inicioPausa = millis();
  while (millis() - inicioPausa < ms) {
    if (musicaActiva) {
      unsigned long tiempoActual = millis();
      int duracionNota = duracionNotas[notaActual];
      int duracionPausaNota = duracionNota * 1.30; 

      if (tiempoActual - ultimoTono >= duracionPausaNota) {
        notaActual++;
        if (notaActual >= totalNotas) {
          notaActual = 0; 
        }
        tone(BUZZER_PIN, notasCumple[notaActual]);
        ultimoTono = tiempoActual;
      } else if (tiempoActual - ultimoTono >= duracionNota) {
        noTone(BUZZER_PIN); 
      }
    }
    delay(1); 
  }
}

// ==========================================
// TRANSICIONES Y BÁSICOS
// ==========================================

void pantallaDeCarga() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(10, 20);
  display.print("Cargando sorpresa...");
  display.drawRect(14, 35, 100, 10, SSD1306_WHITE);
  for(int i = 0; i < 96; i++) {
    display.fillRect(16, 37, i, 6, SSD1306_WHITE);
    display.display();
    pausaConMusica(30); 
  }
}

void transicionCortina() {
  for(int x = 0; x < SCREEN_WIDTH; x++) {
    display.drawLine(x, 0, x, SCREEN_HEIGHT, SSD1306_BLACK);
    display.display();
    pausaConMusica(5);
  }
}

void transicionDisolvencia() {
  for(int i = 0; i < 2000; i++) {
    display.drawPixel(random(0, 128), random(0, 64), SSD1306_BLACK);
    if(i % 50 == 0) display.display();
  }
  display.clearDisplay();
}

void maquinaDeEscribir(String texto, int velocidad) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  for(int i = 0; i < texto.length(); i++) {
    display.print(texto[i]);
    display.display();
    pausaConMusica(velocidad);
  }
}

void creditosScroll(String textos[], int numLineas) {
  int y = 64; 
  int alturaTotal = numLineas * 20; 
  while(y > -alturaTotal) {
    display.clearDisplay();
    display.setTextSize(1);
    for(int i = 0; i < numLineas; i++) {
      int lineaY = y + (i * 20); 
      if(lineaY > -10 && lineaY < 64) {
        int xPos = 64 - ((textos[i].length() * 6) / 2);
        if(xPos < 0) xPos = 0;
        display.setCursor(xPos, lineaY);
        display.print(textos[i]);
      }
    }
    display.display();
    y -= 1; 
    pausaConMusica(60); 
  }
}

// ==========================================
// LAS 5 NUEVAS ANIMACIONES EXTREMAS
// ==========================================

void lluviaDigital() {
  int gotas[16];
  for(int i=0; i<16; i++) gotas[i] = random(-60, 0);
  
  for(int f=0; f<60; f++) {
     display.clearDisplay();
     for(int i=0; i<16; i++) {
       display.drawLine(i*8, gotas[i], i*8, gotas[i]+8, SSD1306_WHITE);
       gotas[i] += random(2, 6);
       if(gotas[i] > 64) gotas[i] = random(-20, 0);
     }
     display.display();
     pausaConMusica(30);
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(15, 20);
  display.print("Tu eres mi linea");
  display.setCursor(10, 35);
  display.print("de codigo favorita");
  display.display();
  pausaConMusica(3000);
}

void pacmanEnamorado() {
  for(int p = -10; p < 110; p += 4) {
    display.clearDisplay();
    
    // Dibujar los puntitos
    for(int d = 20; d < 100; d += 15) {
       if(d > p) display.drawPixel(d, 32, SSD1306_WHITE);
    }
    
    // Dibujar a Pacman
    display.fillCircle(p, 32, 8, SSD1306_WHITE);
    
    // Animación de la boca abriendo y cerrando
    if((p / 4) % 2 == 0) {
      display.fillTriangle(p, 32, p+10, 24, p+10, 40, SSD1306_BLACK);
    }
    
    // El fantasmita al final
    if(p < 95) {
       // Cuerpo de fantasma
       display.fillRoundRect(100, 26, 12, 14, 4, SSD1306_WHITE);
       display.fillRect(100, 33, 12, 7, SSD1306_WHITE);
       // Ojos
       display.fillCircle(103, 30, 1, SSD1306_BLACK);
       display.fillCircle(109, 30, 1, SSD1306_BLACK);
    } else {
       // El fantasma se convierte en corazón
       display.setTextSize(2);
       display.setCursor(95, 24);
       display.write(3); 
    }
    display.display();
    pausaConMusica(40);
  }
  pausaConMusica(1500);
}

void saltoHiperespacial() {
  float x[30], y[30], z[30];
  for(int i=0; i<30; i++) {
    x[i] = random(-64, 64);
    y[i] = random(-32, 32);
    z[i] = random(1, 10);
  }
  
  for(int f=0; f<50; f++) {
    display.clearDisplay();
    for(int i=0; i<30; i++) {
      int px = 64 + (x[i] / z[i]) * 10;
      int py = 32 + (y[i] / z[i]) * 10;
      
      // Dibujar estela
      display.drawLine(px, py, px + (x[i]*0.1), py + (y[i]*0.1), SSD1306_WHITE);
      
      z[i] -= 0.5;
      if(z[i] <= 0) {
        x[i] = random(-64, 64);
        y[i] = random(-32, 32);
        z[i] = 10;
      }
    }
    display.display();
    pausaConMusica(30);
  }
  
  display.clearDisplay();
  display.setTextSize(4);
  display.setCursor(50, 15);
  display.print("J"); // La inicial de Jacqueline en las estrellas
  display.display();
  pausaConMusica(2000);
}

void fuegosArtificiales() {
  // Subida del cohete
  for(int y = 64; y > 20; y -= 3) {
    display.clearDisplay();
    display.fillCircle(64, y, 2, SSD1306_WHITE);
    display.display();
    pausaConMusica(20);
  }
  
  // Explosión (Partículas)
  float px[25], py[25], dx[25], dy[25];
  for(int i=0; i<25; i++) {
    px[i] = 64; 
    py[i] = 20;
    float angulo = random(0, 360) * PI / 180.0;
    float velocidad = random(10, 40) / 10.0;
    dx[i] = cos(angulo) * velocidad;
    dy[i] = sin(angulo) * velocidad;
  }
  
  for(int f = 0; f < 30; f++) {
    display.clearDisplay();
    for(int i = 0; i < 25; i++) {
      display.drawPixel(px[i], py[i], SSD1306_WHITE);
      px[i] += dx[i];
      py[i] += dy[i];
      dy[i] += 0.2; // Efecto de gravedad
    }
    display.display();
    pausaConMusica(30);
  }
}

void munequitosAmor() {
  // Caminan hacia el centro
  for(int f = 0; f < 35; f += 2) {
    display.clearDisplay();
    int x1 = f; // Él (Izquierda)
    int x2 = 128 - f; // Ella (Derecha)
    
    // Él
    display.drawCircle(x1, 30, 4, SSD1306_WHITE);
    display.drawLine(x1, 34, x1, 46, SSD1306_WHITE); // Torso
    display.drawLine(x1, 46, x1 - (f%4), 54, SSD1306_WHITE); // Piernas moviéndose
    display.drawLine(x1, 46, x1 + (f%4), 54, SSD1306_WHITE); 
    
    // Ella
    display.drawCircle(x2, 30, 4, SSD1306_WHITE);
    display.fillTriangle(x2, 36, x2 - 5, 46, x2 + 5, 46, SSD1306_WHITE); // Vestido
    display.drawLine(x2 - 2, 46, x2 - 2, 54, SSD1306_WHITE); // Piernas
    display.drawLine(x2 + 2, 46, x2 + 2, 54, SSD1306_WHITE);
    
    display.display();
    pausaConMusica(50);
  }
  
  // Saca el globo de corazón
  for(int y = 30; y > 5; y -= 2) {
    display.clearDisplay();
    int x1 = 34, x2 = 94; // Posiciones centrales
    
    // Dibujo estático de ambos
    display.drawCircle(x1, 30, 4, SSD1306_WHITE);
    display.drawLine(x1, 34, x1, 46, SSD1306_WHITE);
    display.drawLine(x1, 46, x1 - 3, 54, SSD1306_WHITE);
    display.drawLine(x1, 46, x1 + 3, 54, SSD1306_WHITE);
    
    display.drawCircle(x2, 30, 4, SSD1306_WHITE);
    display.fillTriangle(x2, 36, x2 - 5, 46, x2 + 5, 46, SSD1306_WHITE);
    display.drawLine(x2 - 2, 46, x2 - 2, 54, SSD1306_WHITE);
    display.drawLine(x2 + 2, 46, x2 + 2, 54, SSD1306_WHITE);
    
    // Brazos tomados de la mano
    display.drawLine(x1, 38, x2, 38, SSD1306_WHITE); 
    
    // Globo subiendo
    display.drawLine(64, 38, 64, y + 6, SSD1306_WHITE); // Hilo
    display.setTextSize(2);
    display.setCursor(58, y - 6);
    display.write(3); // Corazón
    
    display.display();
    pausaConMusica(80);
  }
  pausaConMusica(2000);
}

// ==========================================
// RESTO DE ANIMACIONES (CUMPLEAÑOS, MJ, AMOR)
// ==========================================

void felizCumpleanosAnimado(int duracion) {
  unsigned long inicio = millis();
  while(millis() - inicio < duracion) {
    display.clearDisplay();
    for(int i = 0; i < 15; i++) {
      display.drawPixel(random(0, 128), random(0, 64), SSD1306_WHITE);
    }
    display.setTextSize(1);
    display.setCursor(14, 15);
    display.print("Feliz Cumpleanos");
    display.drawLine(98, 13, 102, 13, SSD1306_WHITE); 
    display.setTextSize(2);
    display.setCursor(6, 35);
    display.print("Jacqueline");
    display.display();
    pausaConMusica(150); 
  }
}

void dibujarPastel(bool velasEncendidas) {
  display.clearDisplay();
  display.fillRect(34, 44, 60, 20, SSD1306_WHITE);
  display.fillRect(44, 30, 40, 14, SSD1306_WHITE);
  display.fillRect(54, 20, 20, 10, SSD1306_WHITE);
  display.drawLine(34, 44, 94, 44, SSD1306_BLACK);
  display.drawLine(44, 30, 84, 30, SSD1306_BLACK);
  display.drawLine(58, 12, 58, 19, SSD1306_WHITE);
  display.drawLine(70, 12, 70, 19, SSD1306_WHITE);
  if(velasEncendidas) {
    display.fillCircle(58, 9, 2, SSD1306_WHITE);
    display.fillCircle(70, 9, 2, SSD1306_WHITE);
  }
  display.setTextSize(1);
  display.setCursor(18, 0);
  display.print("Pide un deseo...");
  display.display();
}

void animacionCartaAmor() {
  for(int i = 0; i < 20; i++) {
    display.clearDisplay();
    int sobreX = 44, sobreY = 30;
    display.drawRect(sobreX, sobreY, 40, 24, SSD1306_WHITE);
    if (i < 10) {
      display.drawLine(sobreX, sobreY, sobreX + 20, sobreY + 12 - i, SSD1306_WHITE);
      display.drawLine(sobreX + 40, sobreY, sobreX + 20, sobreY + 12 - i, SSD1306_WHITE);
    } else {
      display.drawLine(sobreX, sobreY, sobreX + 20, sobreY - (i - 10), SSD1306_WHITE);
      display.drawLine(sobreX + 40, sobreY, sobreX + 20, sobreY - (i - 10), SSD1306_WHITE);
      display.setTextSize(1);
      display.setCursor(sobreX + 16, sobreY - (i - 5));
      display.write(3); 
    }
    display.setTextSize(1);
    display.setCursor(10, 5);
    display.print("Tengo un mensaje...");
    display.display();
    pausaConMusica(150);
  }
  pausaConMusica(1000); 
}

void animacionDiaNoche() {
  for (int angulo = 180; angulo >= 0; angulo -= 5) {
    display.clearDisplay();
    float rad = angulo * PI / 180.0;
    int x = 64 + (cos(rad) * 50);
    int y = 60 - (sin(rad) * 40);
    display.fillCircle(x, y, 6, SSD1306_WHITE); 
    display.drawLine(0, 60, 128, 60, SSD1306_WHITE); 
    display.setTextSize(1);
    display.setCursor(15, 10);
    display.print("Pienso en ti de dia...");
    display.display();
    pausaConMusica(50);
  }
  for (int i = 0; i < 30; i++) {
    display.clearDisplay();
    display.fillCircle(100, 20, 8, SSD1306_WHITE);
    display.fillCircle(97, 18, 7, SSD1306_BLACK); 
    display.drawLine(0, 60, 128, 60, SSD1306_WHITE); 
    for (int e = 0; e < i; e++) {
      display.drawPixel(random(0, 128), random(0, 40), SSD1306_WHITE);
    }
    display.setTextSize(1);
    display.setCursor(10, 40);
    display.print("Y de noche tambien.");
    display.display();
    pausaConMusica(100);
  }
  pausaConMusica(2000);
}

void flechaDeAmor() {
  int corazonX = 60;
  int corazonY = 25;
  for(int x = -20; x <= corazonX; x += 4) {
    display.clearDisplay();
    display.setTextSize(3);
    display.setCursor(corazonX, corazonY);
    display.write(3); 
    display.drawLine(x, corazonY + 10, x + 15, corazonY + 10, SSD1306_WHITE); 
    display.fillTriangle(x + 15, corazonY + 10, x + 10, corazonY + 7, x + 10, corazonY + 13, SSD1306_WHITE); 
    display.drawLine(x, corazonY + 10, x - 4, corazonY + 7, SSD1306_WHITE); 
    display.drawLine(x, corazonY + 10, x - 4, corazonY + 13, SSD1306_WHITE);
    display.display();
    pausaConMusica(30);
  }
  for(int i = 0; i < 2; i++) {
    display.clearDisplay();
    display.drawLine(corazonX - 10, corazonY + 10, corazonX + 40, corazonY + 10, SSD1306_WHITE); 
    display.fillTriangle(corazonX + 40, corazonY + 10, corazonX + 35, corazonY + 7, corazonX + 35, corazonY + 13, SSD1306_WHITE);
    display.setTextSize(4);
    display.setCursor(corazonX - 5, corazonY - 5);
    display.write(3);
    display.display();
    pausaConMusica(150);
    display.clearDisplay();
    display.drawLine(corazonX - 10, corazonY + 10, corazonX + 40, corazonY + 10, SSD1306_WHITE);
    display.fillTriangle(corazonX + 40, corazonY + 10, corazonX + 35, corazonY + 7, corazonX + 35, corazonY + 13, SSD1306_WHITE);
    display.setTextSize(3);
    display.setCursor(corazonX, corazonY);
    display.write(3);
    display.display();
    pausaConMusica(150);
  }
  pausaConMusica(1000);
}

void latidoCorazon(int repeticiones) {
  for(int i = 0; i < repeticiones; i++) {
    display.clearDisplay();
    display.setTextSize(4);
    display.setCursor(50, 15);
    display.write(3); 
    display.display();
    pausaConMusica(300);
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(58, 25);
    display.write(3);
    display.display();
    pausaConMusica(300);
  }
}

void corazonFlotante() {
  float angulo = 0;
  for(int x = -20; x < 140; x++) {
    display.clearDisplay();
    int y = 32 + (sin(angulo) * 15); 
    display.setTextSize(2);
    display.setCursor(x, y);
    display.write(3); 
    display.display();
    angulo += 0.2; 
    pausaConMusica(30);
  }
}

void textoLatiendo(String texto, int repeticiones) {
  for(int i = 0; i < repeticiones; i++) {
    display.clearDisplay();
    display.setTextSize(3);
    int xGrande = 64 - ((texto.length() * 18) / 2); 
    display.setCursor(xGrande, 20);
    display.print(texto);
    display.display();
    pausaConMusica(300);
    display.clearDisplay();
    display.setTextSize(2);
    int xPequeno = 64 - ((texto.length() * 12) / 2);
    display.setCursor(xPequeno, 25);
    display.print(texto);
    display.display();
    pausaConMusica(300);
  }
}

void textoRebotando(String texto, int duracion) {
  int x = random(10, 50);
  int y = random(10, 40);
  int dx = 2, dy = 2; 
  int anchoTexto = texto.length() * 6;
  int altoTexto = 8;
  unsigned long inicio = millis();
  while(millis() - inicio < duracion) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(x, y);
    display.print(texto);
    display.display();
    x += dx; y += dy;
    if(x <= 0 || x + anchoTexto >= SCREEN_WIDTH) dx = -dx;
    if(y <= 0 || y + altoTexto >= SCREEN_HEIGHT) dy = -dy;
    pausaConMusica(20); 
  }
}

void fantasmitaVolador() {
  float angulo = 0;
  for(int x = 130; x > -30; x -= 2) {
    display.clearDisplay();
    int y = 20 + (sin(angulo) * 10);
    display.fillRoundRect(x, y, 20, 24, 8, SSD1306_WHITE);
    display.fillRect(x, y+12, 20, 12, SSD1306_WHITE); 
    display.fillTriangle(x, y+23, x+6, y+23, x+3, y+28, SSD1306_WHITE);
    display.fillTriangle(x+7, y+23, x+13, y+23, x+10, y+28, SSD1306_WHITE);
    display.fillTriangle(x+14, y+23, x+20, y+23, x+17, y+28, SSD1306_WHITE);
    display.fillCircle(x+6, y+8, 2, SSD1306_BLACK);
    display.fillCircle(x+14, y+8, 2, SSD1306_BLACK);
    display.fillRoundRect(x+8, y+13, 4, 3, 1, SSD1306_BLACK);
    display.setTextSize(1);
    display.setCursor(x + 25, y);
    display.print("Buu!");
    display.display();
    angulo += 0.3; 
    pausaConMusica(30);
  }
}

void michaelJacksonMoonwalk() {
  for(int x = 110; x > 10; x -= 3) { 
    display.clearDisplay();
    int fase = (x / 6) % 4; 
    display.fillCircle(x, 30, 4, SSD1306_WHITE); 
    display.drawLine(x - 6, 26, x + 6, 26, SSD1306_WHITE); 
    display.fillRect(x - 3, 22, 6, 4, SSD1306_WHITE); 
    display.drawLine(x, 34, x, 48, SSD1306_WHITE);
    display.drawLine(x, 36, x - 6, 42, SSD1306_WHITE); 
    display.drawLine(x, 36, x + 8, 44, SSD1306_WHITE);
    if (fase == 0 || fase == 2) {
       display.drawLine(x, 48, x - 5, 60, SSD1306_WHITE);
       display.drawLine(x, 48, x + 5, 60, SSD1306_WHITE);
    } else if (fase == 1) {
       display.drawLine(x, 48, x - 8, 60, SSD1306_WHITE); 
       display.drawLine(x, 48, x + 4, 54, SSD1306_WHITE); 
       display.drawLine(x + 4, 54, x + 2, 60, SSD1306_WHITE); 
    } else {
       display.drawLine(x, 48, x + 8, 60, SSD1306_WHITE); 
       display.drawLine(x, 48, x - 4, 54, SSD1306_WHITE); 
       display.drawLine(x - 4, 54, x - 2, 60, SSD1306_WHITE); 
    }
    display.setTextSize(1);
    display.setCursor(x + 10, 15);
    display.print("Hee Hee!");
    display.display();
    pausaConMusica(60); 
  }
}

void dibujarMJInclinado(int xBase, int yBase, float angulo) {
  int largoCuerpo = 20;
  int largoPierna = 15;
  int caderaX = xBase + (sin(angulo) * largoPierna);
  int caderaY = yBase - (cos(angulo) * largoPierna);
  int cabezaX = caderaX + (sin(angulo) * largoCuerpo);
  int cabezaY = caderaY - (cos(angulo) * largoCuerpo);
  display.drawLine(xBase, yBase, caderaX, caderaY, SSD1306_WHITE); 
  display.drawLine(caderaX, caderaY, cabezaX, cabezaY, SSD1306_WHITE); 
  display.fillCircle(cabezaX, cabezaY - 4, 4, SSD1306_WHITE);
  display.drawLine(cabezaX - 6, cabezaY - 8, cabezaX + 6, cabezaY - 8, SSD1306_WHITE);
  display.fillRect(cabezaX - 3, cabezaY - 12, 6, 4, SSD1306_WHITE);
  display.drawLine(cabezaX, cabezaY + 4, xBase + 2, yBase - 10, SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(20, 5);
  display.print("Smooth Criminal");
}

void michaelJacksonLean() {
  int x = 64; 
  int yBase = 60; 
  for(int frame = 0; frame <= 20; frame++) {
    display.clearDisplay();
    float inclinacion = (frame / 20.0) * 0.7; 
    dibujarMJInclinado(x, yBase, inclinacion);
    display.display();
    pausaConMusica(50);
  }
  pausaConMusica(500); 
  for(int frame = 20; frame >= 0; frame--) {
    display.clearDisplay();
    float inclinacion = (frame / 20.0) * 0.7; 
    dibujarMJInclinado(x, yBase, inclinacion);
    display.display();
    pausaConMusica(50);
  }
}