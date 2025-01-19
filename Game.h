#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>
#include <string>

class Game{

    public:
        void initialiseGame();
        void runGame();
        void exitGame();
        void drawGame();
        void displayScore();
        void gestionCollision();
        void mouvementPipeAndBase();
    private:
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        int WIDTH = 576 , HEIGHT= 624;
        int  actuelTimer =0, afterGraphicTimer = 0, fps = 33, birdAnimationTimer;
        bool running = true;
        SDL_Surface *icon = nullptr;

        SDL_Texture *background = nullptr;
        SDL_Rect backgroundRect = {0, 0, 576, 512};
        SDL_Texture *backgroundBase = nullptr;
        SDL_FRect backgroundBaseRect = {0, 512, 1152, 112};

        SDL_Texture *blueBirdDownFlap = nullptr;
        SDL_Texture *blueBirdMidFlap = nullptr;
        SDL_Texture *blueBirdUpFlap = nullptr;
        SDL_Texture *pipeGreen = nullptr;
        SDL_Texture *pipeGreenBack = nullptr;
        SDL_FRect birdF = {46, 45, 34, 24};
        SDL_FRect pipes[4][4] = {{576, 300, 52, 320}, {750, 300, 52, 320}, {922, 300, 52, 320}, {1094, 300, 52, 320}};
        SDL_FRect pipes2[4][4]= {{576, 100, 52, 320}, {750, 100, 52, 320}, {922, 300, 52, 320}, {1094, 400, 52, 320}};
        SDL_Rect scoreRect = {288, 10, 24, 36};

        float gravite = 0.5;
        float vitesse = 0.5;
        float impulsion = -8;
        int animationBird = 1;
        int angle = 4;//angle de 5% multiplier par la vitesse
        int ecart = 120;//espace entre les pipes
        int min = 192, max = 320;
        int score = 0;

        SDL_Texture *nombre0 = nullptr;
        SDL_Texture *nombre1 = nullptr;
        SDL_Texture *nombre2 = nullptr;
        SDL_Texture *nombre3 = nullptr;
        SDL_Texture *nombre4 = nullptr;
        SDL_Texture *nombre5 = nullptr;
        SDL_Texture *nombre6 = nullptr;
        SDL_Texture *nombre7 = nullptr;
        SDL_Texture *nombre8 = nullptr;
        SDL_Texture *nombre9 = nullptr;

        SDL_Texture *startImage = nullptr;
        SDL_Texture *gameoverImage = nullptr;
        SDL_Rect startImageRect = {196, 179,184, 267};
        SDL_Rect gameoverImageRect = {192, 291, 192, 42};

        SDL_Event event;//gestion des évènements
        bool NotCollision = true;

        Mix_Chunk *dieSound = nullptr;
        Mix_Chunk *hitSound = nullptr;
        Mix_Chunk *pointSound = nullptr;
        Mix_Chunk *wingSound = nullptr;
};
