
#pragma once
#include<functional>
#include "PacMan/API/GameAPI.h"

class GameObserver final : public PacMan::IGameObserver
{

    std::function<void()> onLifeLostCallback_;

    PacMan::Position position_{ PacMan::PACMAN_START_POSITION };
    int lives_ = PacMan::STARTING_LIVES;
    int score_ = 0;
    bool powerUpActive_ = false;
    double powerUpDuration_ = 0.0;

    PacMan::GameState state_ = PacMan::GameState::Ready;

public:

    void setOnLifeLostCallback(std::function<void()> cb)
    {
        onLifeLostCallback_ = std::move(cb);
    }

    void onLivesChanged(int lives) override
    {
        // Callback-ul se cheama doar cand chiar s-a pierdut o viata
        // (nu si la reset, cand vietile cresc la loc) si doar daca a fost setat.
        const bool lifeLost = lives < lives_;
        lives_ = lives;

        if (lifeLost && onLifeLostCallback_)
        {
            onLifeLostCallback_();
        }
    }

    void onPowerUpActivated(double duration) override
    {
        powerUpDuration_ = duration;
        powerUpActive_ = true;
    }

    void onPowerUpDeactivated() override
    {
        powerUpActive_ = false;
        powerUpDuration_ = 0.0;
    }

    void onPositionChanged(PacMan::Position p) override
    {
        position_ = p;
    }

    void onScoreChanged(int score) override
    {
        score_ = score;
    }

    void onGameStateChanged(PacMan::GameState state) override
    {
        state_ = state;
    }

    PacMan::Position getPosition() const
    {
        return position_;
    }

    int getScore() const
    {
        return score_;
    }

    int getLives() const
    {
        return lives_;
    }

    PacMan::GameState getState() const
    {
        return state_;
    }
};
