#include "Game.h"
#include "TitleState.h"
#include <exception>
#include <iostream>

int main(int argc, char** argv)
{
    try
    {
        Game game("Erick Taira - 222011525", 1200, 900);
        game.Push(new TitleState());
        game.Run();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Erro ao executar o jogo: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
