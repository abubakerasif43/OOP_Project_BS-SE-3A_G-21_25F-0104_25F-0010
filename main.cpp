// ============================================================================
//  main.cpp  -  THE LOCKER HEIST
//  Driver file: it only starts the GameEngine and catches every exception.
// ============================================================================
#include "heist.h"

int main()
{
    // The score board object belongs to main(); the engine only USES it
    // (this is the "association" between GameEngine and LeaderScoreBoard).
    LeaderScoreBoard scoreBoard("leader/scoreBoard.txt");

    // Singleton: ask for the one and only engine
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
            // one screen of the game; returns false when the player exits
            keepRunning = engine->runOneStep();
        }
        catch (const GameException& error)
        {
            // every custom exception of the game ends up here
            engine->handleException(error);
        }
        catch (...)
        {
            cout << "\n[Unexpected error] The game must close.\n";
            keepRunning = false;
        }
    }

    GameEngine::destroyInstance();     // free the engine and the eight people
    return 0;
}
