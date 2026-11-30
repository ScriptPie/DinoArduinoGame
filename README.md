# Google Dino on arduino

## :pencil2: Description

This arduino project is **electical schematic** and **script** was written on C++.
It is just funny game: classical google-dino.
In this project used libraries: *Adatafruit_GFX*, *Adafruit_ST7735* and *SPI*.

___

## :bulb: Electrical Schematic

In electrical schematic include *breadboard*, *many wires*, *pushbutton*, *arduino uno* and *TFT LCD display*. 

<h3 align="center">Electrical Schematics</h3>

<table align="center">
  <tr>
    <td align="center">
      <strong>Wokwi Simulation Electrical Schematic</strong>
    </td>
    <td align="center">
      <strong>Real Electrical Schematic</strong>
    </td>
  </tr>
  <tr>
    <td>
      <img src="images/electrical_schematic.jpg" height="600">
    </td>
    <td>
      <img src="images/real_electrical_schematic.jpg" height="600">
    </td>
  </tr>
</table>

___

## :cactus: Cactus Generation

Cactus generation based on the one vector where has x and y the cactus. These values help to created cactus on current position.
When x positon *lower than 0* cactus respawned on the current **plusedCount**. This value will random number between *200 and 700*.

```c++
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
```
