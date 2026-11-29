#pragma once

#include "Amb.h"
#include "TireEffects.h"
#include "Traffic.h"
#include "World.h"

#include <SFML/Graphics.hpp>
#include <array>
#include <optional>
#include <string>
#include <vector>

enum class AppState {
    MainMenu,
    Playing
};

enum class TransitionState {
    None,
    MenuToGameOut,
    MenuToGameIn
};

enum class ShiftPhase {
    Active,
    Finished
};

enum class UnitState {
    Empty,
    Loading,
    Carrying,
    Unloading
};

enum class CallTier {
    Standard,
    CodeRed
};

struct EmergencyCall {
    unsigned int id = 0;
    sf::Vector2f posPx;
    CallTier tier = CallTier::Standard;
    float timeLeft = 45.0f;
    float maxTime = 45.0f;
};

struct HighScoreEntry {
    std::string name = "BAI";
    int score = 0;
    int deliveries = 0;
    char rank = 'B';
};

struct WorldPopup {
    std::string text;
    sf::Vector2f posPx;
    float life = 1.0f;
    float maxLife = 1.0f;
    sf::Color color;
    unsigned int size = 16;
};

class Game {
public:
    bool init();
    void run();

private:
    void resetRun();
    void spawnCall(unsigned int seedOffset);
    void processEvents();
    void update(float dt);
    void render();
    void renderMainMenu();
    void activateMenuSelection();
    void loadHighScores();
    void saveHighScore(const std::string& name, int newScore, int deliveries, char rank);
    void toggleBorderlessFullscreen();
    void applyViewport();
    void spawnPopup(const std::string& text, sf::Vector2f posPx, sf::Color col, unsigned int size = 16);

    std::vector<WorldPopup> worldPopups;
    bool wasBoostingPrev = false;

    AppState appState = AppState::MainMenu;
    sf::View uiView;
    bool isBorderlessFullscreen = false;
    sf::Texture menuBgTexture;
    sf::Texture menuUiTexture;
    sf::Texture menuAmbTexture;
    std::array<sf::IntRect, 2> menuSirenCursorRects{};
    sf::IntRect menuBtnPlayRect;
    sf::IntRect menuBtnScoresRect;
    int menuSelectedIndex = 0;
    bool showingHighScores = false;
    float menuAnimTimer = 0.0f;
    std::vector<HighScoreEntry> highScores;
    bool highScoreRecordedForRun = false;
    std::string playerNameInput = "BAI";
    bool editingHighScoreName = false;
    sf::Texture highScoresTexture;
    TransitionState transitionState = TransitionState::None;
    float transitionTimer = 0.0f;
    sf::Texture countdownTexture;
    std::array<sf::IntRect, 4> countdownRects{};
    float startCountdownTimer = 0.0f;

    sf::Texture resultsTexture;
    sf::IntRect resultsPanelRect;
    std::array<sf::IntRect, 3> resultsBannerRects{};
    std::array<sf::IntRect, 4> resultsRankRects{};

    sf::RenderWindow window;
    sf::View view;
    sf::Texture playerTexture;
    sf::Texture rivalTexture;
    sf::Texture sirenTexture;
    std::array<sf::IntRect, 5> sirenFrames{};
    sf::Texture turboTexture;
    std::array<sf::IntRect, 4> turboFrames{};

    sf::Font uiFont;
    bool hasUiFont = false;
    sf::Shader vignetteShader;
    bool hasVignetteShader = false;

    sf::Texture speedoTexture;
    sf::IntRect speedoDialRect;
    sf::IntRect speedoNeedleRect;
    float speedoDisplayMps = 0.0f;

    sf::Texture hudTexture;
    sf::IntRect hudHealthFrameRect;
    sf::IntRect hudHealthFillRect;
    sf::IntRect hudTimerFrameRect;
    std::array<sf::IntRect, 10> hudDigitRects{};
    sf::IntRect hudColonRect;

    sf::Texture shiftHudTexture;
    sf::IntRect hudScoreboardFrameRect;
    sf::IntRect hudTurboFrameRect;
    sf::IntRect hudTurboFillRect;

    sf::Texture markersTexture;
    sf::IntRect pickupMarkerRect;
    sf::IntRect dropoffMarkerRect;
    sf::IntRect waypointPickupRect;
    sf::IntRect waypointDropoffRect;
    sf::IntRect waypointRivalRect;
    float shiftMaxTime = 180.0f;
    float shiftTimeLeft = 180.0f;
    float patientHealth = 100.0f;

    ShiftPhase shiftPhase = ShiftPhase::Active;
    UnitState playerState = UnitState::Empty;
    float playerStateTimer = 0.0f;
    CallTier carriedTier = CallTier::Standard;
    int playerDeliveries = 0;

    unsigned int runIndex = 0;
    unsigned int nextCallId = 1;
    std::vector<EmergencyCall> activeCalls;

    sf::Vector2f rivalPosPx;
    int rivalDirX = 1;
    int rivalDirY = 0;
    float rivalAngle = 0.0f;
    UnitState rivalState = UnitState::Empty;
    float rivalStateTimer = 0.0f;
    unsigned int rivalTargetCallId = 0;
    CallTier rivalCarriedTier = CallTier::Standard;
    int rivalDeliveries = 0;
    int rivalScore = 0;
    float rivalHealth = 100.0f;
    float rivalHitCooldown = 0.0f;
    bool rivalLimpMode = false;

    float cleanDriveTimer = 0.0f;
    float hitCooldown = 0.0f;
    float shakeTimer = 0.0f;
    float beaconPulse = 0.0f;
    int flowMultiplier = 1;
    int bestFlow = 1;
    int score = 0;
    char finalRank = 'B';
    std::string statusBanner;
    float statusBannerTimer = 0.0f;

    World world;
    Traffic traffic;
    std::optional<Amb> amb;
    TireEffects effects;
    TireEffects rivalEffects;
};
