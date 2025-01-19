#include "Game.h"

void Game:: initialiseGame(){

    SDL_Init(SDL_INIT_VIDEO||SDL_INIT_AUDIO);
    
    window = SDL_CreateWindow("Flappy Bird", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    icon = IMG_Load("Graphics/icon.png");
    SDL_SetWindowIcon(window,icon);

    background = IMG_LoadTexture(renderer,"Graphics/background.png");
    backgroundBase = IMG_LoadTexture(renderer, "Graphics/base.png");
    blueBirdDownFlap = IMG_LoadTexture(renderer, "Graphics/bluebird-downflap.png");
    blueBirdMidFlap = IMG_LoadTexture(renderer, "Graphics/bluebird-midflap.png");
    blueBirdUpFlap = IMG_LoadTexture(renderer, "Graphics/bluebird-upflap.png");
    pipeGreen = IMG_LoadTexture(renderer, "Graphics/pipe-green.png");
    pipeGreenBack = IMG_LoadTexture(renderer, "Graphics/pipe-green-back.png");

    nombre0 = IMG_LoadTexture(renderer, "Graphics/0.png");
    nombre1 = IMG_LoadTexture(renderer, "Graphics/1.png");
    nombre2 = IMG_LoadTexture(renderer, "Graphics/2.png");
    nombre3 = IMG_LoadTexture(renderer, "Graphics/3.png");
    nombre4 = IMG_LoadTexture(renderer, "Graphics/4.png");
    nombre5 = IMG_LoadTexture(renderer, "Graphics/5.png");
    nombre6 = IMG_LoadTexture(renderer, "Graphics/6.png");
    nombre7 = IMG_LoadTexture(renderer, "Graphics/7.png");
    nombre8 = IMG_LoadTexture(renderer, "Graphics/8.png");
    nombre9 = IMG_LoadTexture(renderer, "Graphics/9.png");

    startImage = IMG_LoadTexture(renderer, "Graphics/message.png");
    gameoverImage = IMG_LoadTexture(renderer, "Graphics/gameover.png");

    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);
    dieSound = Mix_LoadWAV("Sound/die.wav");
    hitSound = Mix_LoadWAV("Sound/hit.wav");
    pointSound = Mix_LoadWAV("Sound/point.wav");
    wingSound = Mix_LoadWAV("Sound/wing.wav");

    for(int i = 0; i < 4; i++){
                
        pipes[i]->y = min + std::rand() % (max-min);          
        pipes2[i]->y = pipes[i]->y - ecart - 320;
               
    }
    //on va afficher le message de debut du jeu jusqu'à ce qu'il clique sur la touche espace
    while(running){
        SDL_RenderCopy(renderer, background, NULL, &backgroundRect);
        SDL_RenderCopyExF(renderer, backgroundBase, NULL, &backgroundBaseRect,0,NULL,SDL_FLIP_NONE);
        SDL_RenderCopy(renderer, startImage, NULL, &startImageRect);
        SDL_RenderPresent(renderer);
        while(SDL_PollEvent(&event)){
            switch(event.type){
                case SDL_KEYDOWN:
                    switch(event.key.keysym.sym){
                        case SDLK_SPACE:
                            running = false;//on fait pour pouvoir quitter la boucle du menu de debut
                            break;
                    }
                break;
            }
        }
    }
    running = true;//pour pouvoir lancer la boucle du jeu car dans la boucle du menu running = false
}

void Game:: displayScore(){
    std::string scoreText = std::to_string(score);
    for(int i = 0; i < scoreText.length(); i++){
        scoreRect.x = (288 - scoreText.length()*12) + i*24;
        switch(scoreText.at(i)){
            case '0':
                SDL_RenderCopy(renderer, nombre0, NULL, &scoreRect);
                break;
            case '1':
                SDL_RenderCopy(renderer, nombre1, NULL, &scoreRect);
                break;
            case '2':
                SDL_RenderCopy(renderer, nombre2, NULL, &scoreRect);
                break;
            case '3':
                SDL_RenderCopy(renderer, nombre3, NULL, &scoreRect);
                break;
            case '4':
                SDL_RenderCopy(renderer, nombre4, NULL, &scoreRect);
                break;
            case '5':
                SDL_RenderCopy(renderer, nombre5, NULL, &scoreRect);
                break;
            case '6':
                SDL_RenderCopy(renderer, nombre6, NULL, &scoreRect);
                break;
            case '7':
                SDL_RenderCopy(renderer, nombre7, NULL, &scoreRect);
                break;
            case '8':
                SDL_RenderCopy(renderer, nombre8, NULL, &scoreRect);
                break;
            case '9':
                SDL_RenderCopy(renderer, nombre9, NULL, &scoreRect);
                break;
        }
    }
}

void Game::gestionCollision(){
     //vérifie que le joueur n'a pas perdu en cognant un rect
        for(int i = 0; i < 4; i++){
            if(SDL_HasIntersectionF(&birdF, pipes[i]) || SDL_HasIntersectionF(&birdF,pipes2[i])){
                if(NotCollision){//ne jouer le son que lors de la première coliision
                    Mix_PlayChannelTimed(-1, hitSound,0, 300);
                    Mix_PlayChannelTimed(-1, dieSound,0, 900);
                }
                NotCollision = false;//on arrête d'animer le deplacement des pipes et de la base mais on anime juste la chute de l'oiseau
                
            }
            else if(birdF.y >= 480){//c'est tout juste quand ça touche la base ou dépasse la base
                if(NotCollision){
                    Mix_PlayChannelTimed(-1, hitSound,0, 300);//si le son de la défaite n'a pas encore étét joué.
                }    
                SDL_RenderCopy(renderer, gameoverImage, NULL, &gameoverImageRect);
                SDL_RenderPresent(renderer);
                running = false;
            }
        } 
        //gestion du score du jeu
        for(int i = 0; i < 4; i++){
            if(birdF.x == pipes[i]->x){
                score++;
                Mix_PlayChannelTimed(-1, pointSound,0, 900);
            }
        }
}

void Game:: mouvementPipeAndBase(){
    backgroundBaseRect.x -= 2;
    if(backgroundBaseRect.x == -576){
        backgroundBaseRect.x = 0;
    }
    for(int i = 0; i < 4; i++){
        pipes[i]->x -= 2;
        pipes2[i]->x -= 2;
        if(pipes[i]->x == -52){
            pipes[i]->y = min + std::rand() % (max-min);
            pipes[i]->x = 668;
            pipes2[i]->x = 668;
            pipes2[i]->y = pipes[i]->y - ecart - 320;
        }
     }
}
void Game:: drawGame(){
    
    SDL_RenderCopy(renderer, background, NULL, &backgroundRect);
    for(int i = 0; i < 4; i++){
        SDL_RenderCopyExF(renderer,pipeGreen,NULL,pipes[i],0, NULL,SDL_FLIP_NONE);
        SDL_RenderCopyExF(renderer,pipeGreen,NULL,pipes2[i],-180, NULL,SDL_FLIP_NONE);

    }
    switch ((animationBird))
    {
        case 1:
            SDL_RenderCopyExF(renderer,blueBirdDownFlap,NULL,&birdF,angle*vitesse, NULL,SDL_FLIP_NONE);
            break;
        case 2:
            SDL_RenderCopyExF(renderer,blueBirdMidFlap,NULL,&birdF,angle*vitesse, NULL,SDL_FLIP_NONE);
            break;
        case 3:
            SDL_RenderCopyExF(renderer,blueBirdUpFlap,NULL,&birdF,angle*vitesse, NULL,SDL_FLIP_NONE);
            break;
    }
    SDL_RenderCopyExF(renderer, backgroundBase, NULL, &backgroundBaseRect,0,NULL,SDL_FLIP_NONE);
    displayScore();
    SDL_RenderPresent(renderer);

}

void Game:: runGame(){
    while(running){
        while(SDL_PollEvent(&event)){
            switch(event.type){
                case SDL_KEYDOWN:
                    switch(event.key.keysym.sym){
                        case SDLK_SPACE:
                            if(NotCollision)
                                vitesse = impulsion;//pour animer la chute de l'oiseau
                                Mix_PlayChannelTimed(-1, wingSound,0, 300);
                            break;
                    }
                break;
                case SDL_QUIT:
                    running = false;
                    break;
            }
        }
        actuelTimer = SDL_GetTicks();
        if(actuelTimer-afterGraphicTimer >= fps){
            vitesse += gravite;//on augmente la vitesse tous les 33millisecondes
            birdF.y += vitesse;
            drawGame();
            gestionCollision();
            if(NotCollision){
                mouvementPipeAndBase();
            }
            afterGraphicTimer = actuelTimer;
        }
        if(actuelTimer-birdAnimationTimer >= 100){//animation de l'oiseau
            
            if(animationBird == 3){
                animationBird = 1;
            }
            else{
                animationBird++;
            } 
            birdAnimationTimer = actuelTimer;
        }
       
    }
    SDL_Delay(2000);//je veux juste que la fenetre reste ouverte pendant un petit moment
}

void Game:: exitGame(){
    SDL_DestroyWindow(window);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyTexture(background);
    SDL_DestroyTexture(backgroundBase);
    SDL_DestroyTexture(blueBirdDownFlap);
    SDL_DestroyTexture(blueBirdMidFlap);
    SDL_DestroyTexture(blueBirdUpFlap);
    SDL_DestroyTexture(pipeGreen);
    SDL_DestroyTexture(pipeGreenBack);
    SDL_DestroyTexture(nombre0);
    SDL_DestroyTexture(nombre1);
    SDL_DestroyTexture(nombre2);
    SDL_DestroyTexture(nombre3);
    SDL_DestroyTexture(nombre4);
    SDL_DestroyTexture(nombre5);
    SDL_DestroyTexture(nombre6);
    SDL_DestroyTexture(nombre7);
    SDL_DestroyTexture(nombre8);
    SDL_DestroyTexture(nombre9);
    SDL_DestroyTexture(startImage);
    SDL_DestroyTexture(gameoverImage);
    SDL_FreeSurface(icon);
    Mix_FreeChunk(dieSound);
    Mix_FreeChunk(hitSound);
    Mix_FreeChunk(pointSound);
    Mix_FreeChunk(wingSound);
    Mix_CloseAudio();
    SDL_Quit();
}