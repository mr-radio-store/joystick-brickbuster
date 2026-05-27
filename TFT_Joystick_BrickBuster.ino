/*
Brick Buster Game

***
Hardware requirement: 
TFT LCD ST7735S, Analog Joystick & UNO
***

1. Wire Connection TFT + UNO
ST7735 Pin	Arduino Pin
VCC	        5V or 3.3V
GND	        GND
CS	        D10
RST	        D9
DC (A0)	D8
SDA (MOSI)	D11
SCK	        D13
2. Wiring for Analog Joystick + Arduino Uno
Joystick Pin	Arduino Uno Pin	Function
VCC	            5V	            Power supply
GND	            GND	            Ground
VRx	            A0	            Horizontal analog input
VRy	            A1	            Vertical analog input
SW	            D2 (optional)	Button (digital read)
*/

#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

// TFT pins
#define TFT_CS 10
#define TFT_RST 9
#define TFT_DC 8

#define JOY_X A0

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// Game Constants
#define SCREEN_W 160
#define SCREEN_H 128
#define PADDLE_W 30
#define PADDLE_H 5
#define BALL_SIZE 4
#define BRICK_W 20
#define BRICK_H 10
#define BRICK_ROWS 3
#define BRICK_COLS 7
#define MAX_RESTARTS 10

int paddleX;
int paddleY = SCREEN_H - 15;

int ballX, ballY;
int ballSpeedX = 2;
int ballSpeedY = -2;

bool bricks[BRICK_ROWS][BRICK_COLS];
int restarts = 0;
bool gameOver = false;

void resetGame() {
  // Reset paddle and ball
  paddleX = (SCREEN_W - PADDLE_W) / 2;
  ballX = SCREEN_W / 2;
  ballY = SCREEN_H - 25;
  ballSpeedX = 2;
  ballSpeedY = -2;

  // Reset bricks
  for (int i = 0; i < BRICK_ROWS; i++)
    for (int j = 0; j < BRICK_COLS; j++)
      bricks[i][j] = true;

  tft.fillScreen(ST77XX_BLACK);
  gameOver = false;
}

void drawBricks() {
  for (int i = 0; i < BRICK_ROWS; i++) {
    for (int j = 0; j < BRICK_COLS; j++) {
      if (bricks[i][j]) {
        tft.fillRect(j * BRICK_W + 2, i * BRICK_H + 10, BRICK_W - 2, BRICK_H - 2, ST77XX_YELLOW);
      } else {
        tft.fillRect(j * BRICK_W + 2, i * BRICK_H + 10, BRICK_W - 2, BRICK_H - 2, ST77XX_BLACK);
      }
    }
  }
}

void showGameOver() {
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_RED);
  tft.setTextSize(2);
  tft.setCursor(30, 50);
  tft.print("Game Over");
  delay(1000);
}

void setup() {
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST77XX_BLACK);
  resetGame();
}

void loop() {
  if (gameOver) {
    restarts++;
    if (restarts >= MAX_RESTARTS) {
      showGameOver();
      while (true); // Stop game forever
    } else {
      resetGame();
    }
  }

  // Read joystick
  int xVal = analogRead(JOY_X);
  if (xVal < 400 && paddleX > 0) paddleX -= 3;
  else if (xVal > 600 && paddleX < SCREEN_W - PADDLE_W) paddleX += 3;

  // Erase ball and paddle
  tft.fillRect(ballX, ballY, BALL_SIZE, BALL_SIZE, ST77XX_BLACK);
  tft.fillRect(paddleX, paddleY, PADDLE_W, PADDLE_H, ST77XX_BLACK);

  // Move ball
  ballX += ballSpeedX;
  ballY += ballSpeedY;

  // Bounce on walls
  if (ballX <= 0 || ballX >= SCREEN_W - BALL_SIZE) ballSpeedX *= -1;
  if (ballY <= 0) ballSpeedY *= -1;

  // Paddle bounce
  if (ballY + BALL_SIZE >= paddleY && ballX + BALL_SIZE >= paddleX && ballX <= paddleX + PADDLE_W) {
    ballSpeedY *= -1;
    ballY = paddleY - BALL_SIZE;
  }

  // Brick collision
  for (int i = 0; i < BRICK_ROWS; i++) {
    for (int j = 0; j < BRICK_COLS; j++) {
      if (bricks[i][j]) {
        int bx = j * BRICK_W + 2;
        int by = i * BRICK_H + 10;
        if (ballX + BALL_SIZE >= bx && ballX <= bx + BRICK_W &&
            ballY + BALL_SIZE >= by && ballY <= by + BRICK_H) {
          bricks[i][j] = false;
          ballSpeedY *= -1;
        }
      }
    }
  }

  // Game over if ball below paddle
  if (ballY > SCREEN_H) {
    gameOver = true;
    return;
  }

  // Draw updated paddle, ball, and bricks
  tft.fillRect(paddleX, paddleY, PADDLE_W, PADDLE_H, ST77XX_GREEN);
  tft.fillRect(ballX, ballY, BALL_SIZE, BALL_SIZE, ST77XX_WHITE);
  drawBricks();

  delay(20); // Control speed
}
