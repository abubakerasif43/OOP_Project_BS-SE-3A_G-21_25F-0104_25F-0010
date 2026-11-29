
// ============================================================================
//  main.cpp  -  THE LOCKER HEIST
//  Driver file: it starts the GameEngine and handles exceptions.
// ============================================================================
#include "heist.h"
#include <exception>

int main()
{
    // The score board object belongs to main().
    // The engine uses it through association.
    LeaderScoreBoard scoreBoard("leader/scoreBoard.txt");

    // Singleton: get the one and only engine.
    GameEngine* engine = GameEngine::getInstance();
    engine->setScoreBoard(&scoreBoard);

    cout << "========================================================\n";
    cout << "                  THE LOCKER HEIST\n";
    cout << "         A Detective Game backed by OOP Principles\n";
    cout << "========================================================\n";
    cout << "A locker hidden behind a bookshelf in the Study Room was\n";
    cout << "robbed during a party. Collect letters, form two words and\n";
    cout << "find the culprit before your credibility runs out.\n";

    bool keepRunning = true;

    while (keepRunning)
    {
        try
        {
            // One screen of the game.
            keepRunning = engine->runOneStep();
        }
        catch (const GameException& error)
        {
            // Handle custom game exceptions.
            engine->handleException(error);
        }
        catch (const exception& error)
        {
            // Display standard C++ exception details.
            cout << "\n[Standard Error] " << error.what() << "\n";
            keepRunning = false;
        }
        catch (...)
        {
            // Handle any other unexpected error.
            cout << "\n[Unexpected error] The game must close.\n";
            keepRunning = false;
        }
    }

    GameEngine::destroyInstance();

    return 0;
}
