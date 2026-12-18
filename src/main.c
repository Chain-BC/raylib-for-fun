#include "raylib.h"
#include "raymath.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>

#define MAX_GRID_CELLS 25
#define MAX_SNAKE_SIZE MAX_GRID_CELLS * MAX_GRID_CELLS
#define PLAY_MSG "PRESS SPACE TO PLAY!"
#define GAMEOVER_MSG "GAME OVER!"
#define BACKTOMENU_MSG "PRESS SPACE TO RETURN TO THE MAIN MENU"

// Types and Structures Definition
typedef enum GameScreen {LOGO = 0, TITLE, GAMEPLAY, GAMEOVER} GameScreen;
typedef enum Direction {UP = 0, DOWN, LEFT, RIGHT} Direction;

typedef struct {
	int x;
	int y;
} Point;

typedef struct {
	Point segments[MAX_SNAKE_SIZE];
	int length;
	int segmentSize;
	//Color headColor;
	Color bodyColor;
} Snake;

typedef struct {
	Point cell;
	Color color;
	int size;
} FruitData;

int main ()
{
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(1280, 720, "Not a Snake");

	int monitor = GetCurrentMonitor();
	int monitorWidth = GetMonitorWidth(monitor);
	int monitorHeight = GetMonitorHeight(monitor);

	SetWindowSize(monitorWidth, monitorHeight);
	ToggleFullscreen();
	SetTargetFPS(60);

	// Constants and Gameplay Changing Variables
	const int screenWidth = GetScreenWidth();
	const int screenHeight = GetScreenHeight();

	int miniScreenStartX = screenWidth/2 - screenHeight/2;
	int miniScreenStartY = screenHeight/2 - screenHeight/2;
	const int gridCellSize = screenHeight / MAX_GRID_CELLS;

	GameScreen currentScreen = LOGO;
	int frameCount = 0;
	bool gameoverTriggered = false;
	float frameTimeCount = 0;

	// For the "snake"
	Snake player = { 0 };
	player.segments[0] = (Point){ 2, 2 };
	//player.headColor = DARKGREEN;
	player.bodyColor = GREEN;
	player.segmentSize = gridCellSize;
	player.length = 1;

	const float speed = 10.0f; // in frames per cell
	float speedVariable = 0.0f; // subtracted from speed to make the snake go faster over time
	float movingDirection = 1.0f;
	Direction lastDirection = RIGHT;
	Direction currentDirection = RIGHT;
	bool hasMoved = false;

	// For the fruit
	FruitData fruit = { 0 };
	fruit.cell = (Point){ GetRandomValue(0, MAX_GRID_CELLS - 1), GetRandomValue(0, MAX_GRID_CELLS - 1)};
	fruit.color = RED;
	fruit.size = gridCellSize/3;
	
	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		// 
		// Screen management and transitions
		//
		switch (currentScreen)
		{
			
			case LOGO:
				frameCount++;

				if (frameCount > 120)
				{
					currentScreen = TITLE;
				}
				break;

			case TITLE:
				if (IsKeyPressed(KEY_SPACE)) 
				{
					currentScreen = GAMEPLAY;
				}
				break;

			case GAMEPLAY:
				if (gameoverTriggered) 
				{
					currentScreen = GAMEOVER;
					frameTimeCount = 0;
				}
				break;

			case GAMEOVER:
				if (IsKeyPressed(KEY_SPACE)) 
				{
					currentScreen = TITLE;
				}
				
			default: break;
		}

		// 
		// Gameplay logic and input handling
		//
		if (currentScreen == GAMEPLAY)
		{
			frameTimeCount += GetFrameTime() * 60;

			// For detecting input
			if ((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && lastDirection != RIGHT)
			{
				movingDirection = -1.0f;
				currentDirection = LEFT;
			}
			else if ((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && lastDirection != LEFT)
			{
				movingDirection = 1.0f;
				currentDirection = RIGHT;
			}
			else if ((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && lastDirection != DOWN)
			{
				movingDirection = -1.0f;
				currentDirection = UP;
			}
			else if ((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && lastDirection != UP)
			{
				movingDirection = 1.0f;
				currentDirection = DOWN;
			}

			// For handling new position of the head segment
			float moveInterval = Clamp(speed - speedVariable, 2.0f, speed);
			if (frameTimeCount >= moveInterval) {

				// Check if the player has eaten the fruit
				if (player.segments[0].x == fruit.cell.x && player.segments[0].y == fruit.cell.y)
				{
					// Necessary so the fruit doesn't spawn on the snake
					for (int i = 0; i < player.length; i++)
					{
						if (player.segments[i].x == fruit.cell.x && player.segments[i].y == fruit.cell.y)
						{
							fruit.cell.x = GetRandomValue(0, MAX_GRID_CELLS - 1);
							fruit.cell.y = GetRandomValue(0, MAX_GRID_CELLS - 1);
							i = -1; // Reset the loop to check again
						} 
					}
					speedVariable += 0.15f;
	
					// Add a new segment to the snake
					player.segments[player.length] = (Point){ player.segments[player.length - 1].x, player.segments[player.length - 1].y };
					player.length++;

				}

				// Move the snake segments in reverse order to avoid overwriting positions (before moving the head)
				for (int i = player.length - 1; i > 0; i--)
				{
					player.segments[i] = player.segments[i - 1];
				}

				// Move the head segment based on the last direction
				if (currentDirection == RIGHT || currentDirection == LEFT)
				{
					player.segments[0].x += movingDirection;
					lastDirection = currentDirection;
					frameTimeCount = 0;
				}
				if (currentDirection == UP || currentDirection == DOWN)
				{
					player.segments[0].y += movingDirection;
					lastDirection = currentDirection;
					frameTimeCount = 0;
				}

				// No deaths yet
				if (player.segments[0].x < 0) player.segments[0].x = 0;
				else if (player.segments[0].x >= MAX_GRID_CELLS) player.segments[0].x = MAX_GRID_CELLS - 1;
				if (player.segments[0].y < 0) player.segments[0].y = 0;
				else if (player.segments[0].y >= MAX_GRID_CELLS) player.segments[0].y = MAX_GRID_CELLS - 1;
			}
		}

		// 
		// Everything drawing
		//
		BeginDrawing();

			// Setup the back buffer for drawing (clear color and depth buffers)
			ClearBackground(RAYWHITE);

			// For handling gameplay and logic
			switch (currentScreen)
			{
				case LOGO:
					DrawRectangle(screenWidth/2 - 128, screenHeight/2 - 128, 256, 256, BLACK);
					DrawRectangle(screenWidth/2 - 112, screenHeight/2 - 112, 224, 224, RAYWHITE);
					DrawText("raylib", screenWidth/2 - 44, screenHeight/2 + 48, 50, BLACK);
					break;
				
				case TITLE:
					DrawRectangle(screenWidth/10, screenHeight/10, screenWidth * 4/5, screenHeight * 4/5, BLACK);
					DrawText(PLAY_MSG, screenWidth/2 - MeasureText(PLAY_MSG, 100) / 2, screenHeight/2, 100, RAYWHITE);
					break;

				case GAMEPLAY:
					ClearBackground(BLACK);

					// Drawing the grid and playable area
					DrawRectangle(miniScreenStartX, miniScreenStartY, ceil(screenHeight / MAX_GRID_CELLS) * MAX_GRID_CELLS, ceil(screenHeight / MAX_GRID_CELLS) * MAX_GRID_CELLS, RAYWHITE);
					
					for (int y = 0; y <= MAX_GRID_CELLS; y++)
					{
						DrawLine(miniScreenStartX, miniScreenStartY + y*gridCellSize, miniScreenStartX + MAX_GRID_CELLS*gridCellSize, miniScreenStartY + y*gridCellSize, LIGHTGRAY);
					}

					for (int x = 0; x <= MAX_GRID_CELLS; x++)
					{
						DrawLine(miniScreenStartX + x*gridCellSize, miniScreenStartY, miniScreenStartX + x*gridCellSize, miniScreenStartY + MAX_GRID_CELLS*gridCellSize, LIGHTGRAY);
					}
					// Fruit
					DrawCircle(miniScreenStartX + fruit.cell.x*gridCellSize + gridCellSize/2, miniScreenStartY + fruit.cell.y*gridCellSize + gridCellSize/2, fruit.size, fruit.color);

					// Snake
					// Draw the head one color
					//DrawRectangle(miniScreenStartX + player.segments[0].x*gridCellSize, miniScreenStartY + player.segments[0].y*gridCellSize, gridCellSize, gridCellSize, player.headColor);
					// Draw the rest another color
					for (int i = 0; i < player.length; i++)
					{
						DrawRectangle(miniScreenStartX + player.segments[i].x*gridCellSize, miniScreenStartY + player.segments[i].y*gridCellSize, gridCellSize, gridCellSize, player.bodyColor);
					}
					break;

				case GAMEOVER:
					DrawRectangle(screenWidth/10, screenHeight/10, screenWidth * 4/5, screenHeight * 4/5, BLACK);
					DrawText(GAMEOVER_MSG, screenWidth/2, screenHeight/2, 5, RAYWHITE);
					break;
					break;
				default: break;
			}
		
		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();
	}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}