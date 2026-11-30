#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>

#define TFT_CS 10
#define TFT_DC 9
#define TFT_RST 8

Adafruit_ST7735 tft(TFT_CS, TFT_DC, TFT_RST);

const char dino[19][20] = {
  "..........++++++++.",
  ".........++.+++++++",
  ".........++++++++++",
  ".........++++++++++",
  ".........++++++++++",
  ".........+++++.....",
  "+........++++++++..",
  "+.......++++++......",
  "++....++++++++......",
  "+++..+++++++++++++..",
  "+++++++++++++++..+..",
  "++++++++++++++......",
  ".++++++++++++........",
  "..+++++++++++........",
  "...+++++++++.........",
  "....+++++++...........",
  ".....+++++...........",
  "......+..+...........",
  "......++..++........."
};

const char cactus[10][7] = {
  "...+...",
  "...+..+",
  "+..+..+",
  "+..++++",
  "++++...",
  "...+...",
  "...+...",
  "...+...",
  "...+...",
  "...+..."
};

int groundY = 100;
int borderWeight = 4;

void draw_dino(int x, int y)
{
  y -= 18 * 2;
  for(int i = 0; i < 19; i++)
  {
    for(int j = 0; j < 19; j++)
    {
      if(dino[i][j] == '+')
      {
        //tft.drawPixel(j * 2 + x, i * 2 + y, ST77XX_BLACK);
        tft.drawRect(j * 2 + x, i * 2 + y, 2, 2, ST7735_WHITE);
      }
    }
  }
}

int cactusPos[1][2] = {{100, 100}};
int speed = 12;
int countRun = 0;
int plusedCount = 350;

void update_cactuses()
{
  for(int i = 0; i < 1; i++)
  {
    if(cactusPos[i][0] >= 0)
    {
      cactusPos[i][0] -= speed;
    }
    else
    {
      plusedCount = random(200, 700);
      cactusPos[i][0] += plusedCount;
    }
  }
}

void draw_cactus(int x, int y)
{
  y -= 10 * 2;
  for(int i = 0; i < 10; i++)
  {
    for(int j = 0; j < 7; j++)
    {
      if(cactus[i][j] == '+')
      {
        tft.drawRect(j * 2 + x, i * 2 + y, 2, 2, ST7735_WHITE);
      }
    }
  }
}

int dinoX = 10;
int dinoY = 100;
bool isJumped = false;
int jumpForce = 4;
int countFrames = 8;
int countFrame = 0;

void jump()
{
  if(isJumped == false)
  {
    isJumped = true;
    countFrame = 0;
  }
  else
  {
    if(countFrame == countFrames)
    {
      countFrame = 0;
      isJumped = false;
    }
  }
}

void jumpReplay()
{
  countFrame += 1;
  if(countFrame <= countFrames / 2)
    dinoY -= jumpForce * 2;
  else
    dinoY += jumpForce * 2;
  if(countFrame == countFrames)
  {
    countFrame = 0;
    isJumped = false;
  }
}



void draw_ground()
{
  tft.drawLine(0, groundY, 320, groundY, ST7735_WHITE);
}

int button = 2;
int counts = 0;
bool isLose = false;

void setup() {
  pinMode(button, INPUT_PULLUP);
  tft.initR(INITR_BLACKTAB);
  tft.fillScreen(ST7735_BLACK);
  draw_ground();
  draw_dino(10, 100);
  draw_cactus(100, 100);
  tft.setCursor(100, 25);
  tft.println("0");
}

void loop() {
  if(isLose == false)
  {
    countRun += 1;
    if(digitalRead(button) == LOW)
    {
      tft.fillScreen(ST7735_BLACK);
      draw_ground();
      draw_dino(dinoX, dinoY);
      tft.setCursor(100, 25);
      tft.println(String(countRun));
      jump();
    }
    if(isJumped == true)
    {
      jumpReplay();
      tft.fillScreen(ST7735_BLACK);
      draw_ground();
      draw_dino(dinoX, dinoY);
      tft.setCursor(100, 25);
      tft.println(String(countRun));
    }
    update_cactuses();
    if(cactusPos[0][0] <= tft.height())
    {
      tft.fillScreen(ST7735_BLACK);
      draw_ground();
      draw_dino(dinoX, dinoY);
      tft.setCursor(100, 25);
      tft.println(String(countRun));
      draw_cactus(cactusPos[0][0], cactusPos[0][1]);
    }
  }
  
  if(cactusPos[0][0] <= dinoX + 20 && cactusPos[0][1] <= dinoY + 15 && isLose == false)
  {
    isLose = true;
    tft.fillScreen(ST7735_BLACK);
    tft.setCursor(10, 50);
    tft.println("YOU LOSE");
    tft.setCursor(10, 60);
    tft.println("YOUR COUNTS: " + String(countRun));
    tft.setCursor(10, 70);
    tft.println("CLICK TO REPLAY!");
  }
  if(isLose == true)
  {
    if(digitalRead(button) == LOW)
    {
      cactusPos[0][0] = 100;
      cactusPos[0][1] = 100;
      dinoX = 10;
      dinoY = 100;
      isJumped = false;
      countFrame = 0;
      counts = 0;
      countRun = 0;
      pinMode(button, INPUT_PULLUP);
      tft.initR(INITR_BLACKTAB);
      tft.fillScreen(ST7735_BLACK);
      draw_ground();
      draw_dino(10, 100);
      draw_cactus(100, 100);
      tft.setCursor(100, 25);
      tft.println("0");
      isLose = false;
    }
  }

  delay(30);
}