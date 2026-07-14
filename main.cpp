#include<string>
#include <algorithm>
#include "raylib.h"

//Window stuff
const int w_width = 1280;
const int w_height = 720;
bool gameover = false;


class circle{
    public:
    float x_position;
    float y_position;
    float x_velocity;
    float y_velocity;
    Color color;
    float radius ;

    
    

    circle(float x , float y , Color color ,float radius,float speed_x,float speed_y){
        this->x_position = x;
        this->y_position = y;
        this->color = color;
        this->radius = radius;
        this->x_velocity = speed_x;
        this->y_velocity = speed_y;
        
    }
    float get_y(){
        return y_position;
    }

    void Draw(){
        DrawCircle(x_position , y_position , radius, color);
        return;
    }

    void Move_ball(){

      
        if(y_position + radius > GetScreenHeight() || y_position - radius < 0){
            
            y_velocity*=-1;            
        }
        x_position += x_velocity * GetFrameTime();
        y_position += y_velocity * GetFrameTime();

    }


};
//This is the paddle
class rectangle{
     public:
    float height;
    float width;
    float x_position;
    float y_position;
    float y_velocity;
    Color color;

    
    rectangle(float width , float height ,float x_position , float y_position , Color color){
        this->color = color;
        this->height = height;
        this->width = width;
        this->x_position = x_position;
        this->y_position = y_position;
    }


    void Draw(){
        DrawRectangle(x_position,y_position,width,height,color);
        return;
        
    }


    void Move_paddle(){
        if(IsKeyDown(KEY_W)){
            y_position -= 300* GetFrameTime();
        }
        if(IsKeyDown(KEY_S)){
            y_position += 300* GetFrameTime();
        }

        if(y_position + height > GetScreenHeight()){
            y_position = GetScreenHeight() -height;
        }
        if(y_position < 0 ){
            y_position = 0;
        }

    }
};

//Controls the cpu_paddle
class cpu_paddle{

public:
    float height;
    float width;
    float x_position;
    float y_position;
    float y_velocity;
    Color color;


    cpu_paddle(float width , float height ,float x_position , float y_position , Color color){
        this->color = color;
        this->height = height;
        this->width = width;
        this->x_position = x_position;
        this->y_position = y_position;
    }


    void Draw(){
        DrawRectangle(x_position,y_position,width,height,color);
        return;
        
    }

    void Move_cpu_paddle(circle ball){
        if(y_position + (height / 2) > ball.get_y()){
            y_position -= 1000* GetFrameTime();
        }
        if(y_position + (height / 2) < ball.get_y()){
            y_position += 1000* GetFrameTime();
        }

        if(y_position + height > GetScreenHeight()){
            y_position = GetScreenHeight() -height;
        }
        if(y_position < 0 ){
            y_position = 0;
        }

    }

};

//fucntion to check the collision

bool Is_touching(circle ball, rectangle player) {
    float closest_x = std::clamp(ball.x_position, player.x_position, player.x_position + player.width);
    float closest_y = std::clamp(ball.y_position, player.y_position, player.y_position + player.height);
    
    float distance_x = ball.x_position - closest_x;
    float distance_y = ball.y_position - closest_y;
    
    float distance_squared = (distance_x * distance_x) + (distance_y * distance_y);
    return distance_squared <= (ball.radius * ball.radius);
}

bool Is_touching(circle ball, cpu_paddle player) {
    float closest_x = std::clamp(ball.x_position, player.x_position, player.x_position + player.width);
    float closest_y = std::clamp(ball.y_position, player.y_position, player.y_position + player.height);
    
    float distance_x = ball.x_position - closest_x;
    float distance_y = ball.y_position - closest_y;
    
    float distance_squared = (distance_x * distance_x) + (distance_y * distance_y);
    return distance_squared <= (ball.radius * ball.radius);
}

int main(){


//initialise the var
circle ball(w_width/2 , w_height/2 , WHITE , 30,425, 425);
rectangle player_1(20,120, 5, (w_height - 120)/2 ,WHITE);
cpu_paddle computer(20,120, w_width - 25, (w_height - 120)/2 ,WHITE);

int player_score = 0;
int cpu_score = 0;


InitWindow(w_width,w_height,"Pong");
SetTargetFPS(60);



while(!WindowShouldClose()){

    if(Is_touching(ball ,player_1)  ){
        ball.x_velocity = std::abs(ball.x_velocity);
    }
    if(Is_touching(ball,computer)){
        ball.x_velocity=-std::abs(ball.x_velocity);
    }
    if(ball.x_position <=0 ){
        cpu_score++;
        ball.x_position = w_width/2;
        ball.y_position = w_height/2;
    }
    if(ball.x_position > w_width ){
        player_score++;
        ball.x_position = w_width/2;
        ball.y_position = w_height/2;
    }
    
       if(cpu_score > 2 || player_score > 2){
        gameover = true;
    }
     while(gameover && !WindowShouldClose()){

        if (IsKeyPressed(KEY_ENTER)) {
        player_score = 0;
        cpu_score = 0;
        gameover = false;
    }
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("GAMEOVER",w_width/2-500 , w_height/2,100 , WHITE);
         EndDrawing();
    }
    BeginDrawing();
    ClearBackground(BLACK);
    DrawFPS(10,10);
    DrawText(TextFormat("Score: %d", player_score),w_width/2-500 , 0,20 , WHITE);
    DrawText(TextFormat("Score: %d", cpu_score),w_width/2+500 , 0,20 , WHITE);
    DrawLine(w_width/2 , 0 ,w_width/2,w_height,WHITE);
    player_1.Draw();
    ball.Draw();
    computer.Draw();
    computer.Move_cpu_paddle(ball);
    player_1.Move_paddle();
    ball.Move_ball();
    EndDrawing();

 
   
}


CloseWindow();
return 0;
}