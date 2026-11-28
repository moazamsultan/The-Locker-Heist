// =====================================================================
//  THE LOCKER HEIST - A Detective Game backed by Principles of OOP
//  File: main.cpp  (Driver - runs the GameEngine)
//  All game exceptions are caught here in main().
// =====================================================================
#include "heist.h"
#include <cstdlib>
#include <ctime>

static void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    string dummy;
    getline(cin, dummy);
}

int main()
{
    srand((unsigned int)time(0));

    LeaderBoard scoreBoard("scoreBoard.txt");
    GameEngine* engine = GameEngine::getInstance();   // Singleton
    engine->setLeaderBoard(&scoreBoard);              // Association

    // Startup: title + short scenario
    engine->showTitle();
    try
    {
        engine->showFile("about.txt");
    }
    catch (GameException& e)
    {
        cout << e.what() << "\n";
    }

    while (engine->getState() != EXIT)
    {
        try
        {
            engine->setState(MENU);
            engine->showMainMenu();
            int choice = readInt("Choice: ");
            if (!cin)
                choice = EXIT_GAME;   // input stream closed

            switch (choice)
            {
            case NEW_GAME:
                engine->startNewGame();
                while (engine->getState() == PLAYING && cin)
                {
                    try
                    {
                        engine->showStatus();
                        engine->showGameMenu();
                        int gameChoice = readInt("Choice: ");
                        engine->playTurn(gameChoice);
                    }
                    catch (GameException& e)
                    {
                        cout << e.what() << "\n";
                    }
                }
                pauseScreen();
                clearScreen();
                cout << "Screen Cleared!\n";
                break;

            case LEADER_BOARD:
                scoreBoard.display();
                break;

            case ABOUT:
                engine->showFile("about.txt");
                break;

            case RULES:
                engine->showFile("rules.txt");
                break;

            case EXIT_GAME:
                engine->setState(EXIT);
                cout << "Good bye, Detective.\n";
                break;

            default:
                throw InvalidInputException("Choose an option from 1 to 5.");
            }
        }
        catch (GameException& e)
        {
            cout << e.what() << "\n";
        }
    }

    GameEngine::destroyInstance();
    return 0;
}
