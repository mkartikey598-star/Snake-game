#include <iostream>
    #include "raylib.h"
    #include <deque>

    using namespace std;
    Color green = {173, 204 ,96 , 255};
    Color darkGreen = {43 , 51 , 24 , 255};

    int cellSize = 30;
    int cellcount = 25;

    double lastupdatetime  = 0;

    bool EventTriggered(double interval){
        double currenttime = GetTime();
        if ((currenttime - lastupdatetime) >= interval){
            lastupdatetime = currenttime;
            return true;
        }
        return false;
    }
    class Snake{
        public:
            deque<Vector2> body = {Vector2{6 , 9}, Vector2{5, 9} , Vector2{4 , 9}};
            Vector2 direction = {1, 0};

            void Draw()
            {
                for (size_t i = 0; i < body.size(); i++){
                     
                    float x = body[i].x;
                    float y = body[i].y;
                    Rectangle segment = {x*cellSize , y*cellSize , (float)cellSize , (float)cellSize};
                    DrawRectangleRounded(segment , 0.5 , 6 , darkGreen);
                } 
            }
            void Update(){
                     body.pop_back();
                     float newX = body[0].x + direction.x;
                     float newY = body[0].y + direction.y;
                     
                     
                     if (newX < 0) newX = cellcount - 1;
                     if (newX >= cellcount) newX = 0;
                     if (newY < 0) newY = cellcount - 1;
                     if (newY >= cellcount) newY = 0;
                     
                     body.push_front({newX, newY});
            }
            
            bool CheckSelfCollision(){
                
                for (size_t i = 1; i < body.size(); i++){
                    if (body[0].x == body[i].x && body[0].y == body[i].y){
                        return true; 
                    }
                }
                return false; 
            }

    };

class Food{
    public:
        Vector2 position = {5, 6};
        Texture2D texture;

        
        Food(){
            texture = LoadTexture("graphics/Reddot-small.png");
            
            position = GetRandomPosition();
            cout << "Food spawned at: (" << position.x << ", " << position.y << ")" << endl;
        }

~Food(){
            if (texture.id) UnloadTexture(texture);
}
        
        void Draw(){
            
            if (texture.id > 0) {
                DrawTextureEx(texture, {position.x * cellSize, position.y * cellSize}, 0.0f, (float)cellSize / texture.width, WHITE);
            } else {
                DrawRectangle((int)(position.x * cellSize), (int)(position.y * cellSize), cellSize - 2, cellSize - 2, RED);
            }
        }
        Vector2 GetRandomPosition(){
            float x = (float)GetRandomValue(0, cellcount - 1);
            float y = (float)GetRandomValue(0, cellcount - 1);
            return Vector2{x, y};
        }

};
    class Game{
        public:
            Snake snake;
            Food food;
            int score = 0;
            bool gameOver = false;

            void Reset(){
                
                snake.body = {Vector2{6, 9}, Vector2{5, 9}, Vector2{4, 9}};

                snake.direction = {1, 0};
                food.position = food.GetRandomPosition();
                score = 0;
                gameOver = false;
                cout << "Game restarted!" << endl;
            }

            void Draw(){
                Color gridColor = {100, 120, 80, 100}; 
                for (int i = 0; i <= cellcount; i++){
                    
                    DrawLine(i * cellSize, 0, i * cellSize, cellcount * cellSize, gridColor);
                    
                    DrawLine(0, i * cellSize, cellcount * cellSize, i * cellSize, gridColor);
                }
            
            food.Draw();
            snake.Draw();
                
                DrawText(TextFormat("Score: %i", score), 10, 10, 20, WHITE);
                DrawText(TextFormat("Food: (%.0f, %.0f)", food.position.x, food.position.y), 10, 40, 20, WHITE);
                DrawText(TextFormat("Snake Head: (%.0f, %.0f)", snake.body[0].x, snake.body[0].y), 10, 70, 20, WHITE);
                DrawText(TextFormat("Snake Size: %i", (int)snake.body.size()), 10, 100, 20, WHITE);
                
                
                if (gameOver){
                    DrawText("GAME OVER! Snake hit itself!", 200, 350, 30, RED);
                    DrawText(TextFormat("Final Score: %i", score), 250, 400, 25, RED);
                    DrawText("Press SPACE to restart", 250, 450, 20, YELLOW);
                }
            }
            void Update(){
                if (gameOver) return; 
                
                snake.Update();
                
                
                if (snake.CheckSelfCollision()){
                    gameOver = true;
                    cout << "GAME OVER! Snake hit itself. Final Score: " << score << endl;
                    return;
                }
                
                CheckCollisionsWithFood();
            }

            void CheckCollisionsWithFood(){
                if (snake.body[0].x == food.position.x && snake.body[0].y == food.position.y){
                    cout << "Eating Food! Score: " << ++score << endl;
                    food.position = food.GetRandomPosition();
                    cout << "Food spawned at: " << food.position.x << ", " << food.position.y << endl;
                    
                    snake.body.push_back(snake.body.back());
                }
            }

    };
    int main() {
            cout << "Starting Snake Game..." << endl;
            InitWindow( cellSize * cellcount , cellSize * cellcount , "Retro Snake Game" );
            SetTargetFPS(60);
            Game game = Game();
            while(WindowShouldClose() == false){

                BeginDrawing();
                    if (IsKeyPressed(KEY_SPACE) && game.gameOver){
                        game.Reset();
                    }
                    
                    if (EventTriggered(0.2)){
                        game.Update();
                    }
                    if (IsKeyPressed(KEY_UP) && game.snake.direction.y != 1) game.snake.direction = {0, -1};
                    if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y != -1) game.snake.direction = {0, 1};
                    if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x != 1) game.snake.direction = {-1, 0};
                    if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x != -1) game.snake.direction = {1, 0};
                ClearBackground(green);
                game.Draw();
                EndDrawing();
            }

            CloseWindow();
            return 0;
        }




    

