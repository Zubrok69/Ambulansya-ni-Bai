#include "Game.h"
#include "Constants.h"

#include <nlohmann/json.hpp>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <optional>
#include <sstream>

bool Game::init()
{
    window.create(
        sf::VideoMode({ static_cast<unsigned int>(Constants::WIN_W), static_cast<unsigned int>(Constants::WIN_H) }),
        "Ambulansya ni Bai",
        sf::Style::Titlebar | sf::Style::Close
    );
    window.setVerticalSyncEnabled(true);

    if (!playerTexture.loadFromFile("Assets/Bai.png"))
        return false;

    if (!rivalTexture.loadFromFile("Assets/Vehicles/out/sprites/rival_ambulance_lit.png"))
        return false;
    rivalTexture.setSmooth(false);

    if (!sirenTexture.loadFromFile("Assets/Vehicles/siren_out/siren_lights.png"))
        return false;
    sirenTexture.setSmooth(false);
    {
        std::ifstream f("Assets/Vehicles/siren_out/siren_lights.json");
        if (!f) return false;
        nlohmann::json sj = nlohmann::json::parse(f);
        const auto& frObj = sj["frames"];
        const std::array<const char*, 5> keys = {
            "siren_red", "siren_blue", "siren_bar_0", "siren_bar_1", "siren_headlight"
        };
        for (std::size_t i = 0; i < keys.size(); ++i) {
            const auto& fr = frObj[keys[i]]["frame"];
            sirenFrames[i] = sf::IntRect(
                { fr["x"].get<int>(), fr["y"].get<int>() },
                { fr["w"].get<int>(), fr["h"].get<int>() }
            );
        }
    }

    if (!turboTexture.loadFromFile("Assets/Vehicles/out/turbo_effect.png"))
        return false;
    turboTexture.setSmooth(false);
    {
        std::ifstream f("Assets/Vehicles/out/turbo_effect.json");
        if (!f) return false;
        nlohmann::json tj = nlohmann::json::parse(f);
        const auto& frObj = tj["frames"];
        for (int i = 0; i < 4; ++i) {
            const auto& fr = frObj["turbo_flame_" + std::to_string(i)]["frame"];
            turboFrames[i] = sf::IntRect(
                { fr["x"].get<int>(), fr["y"].get<int>() },
                { fr["w"].get<int>(), fr["h"].get<int>() }
            );
        }
    }

    if (!speedoTexture.loadFromFile("Assets/UI/speedo_out/speedometer.png"))
        return false;
    speedoTexture.setSmooth(false);
    {
        std::ifstream f("Assets/UI/speedo_out/speedometer.json");
        if (!f) return false;
        nlohmann::json sj = nlohmann::json::parse(f);
        const auto& frObj = sj["frames"];
        const auto& dial = frObj["speedo_dial"]["frame"];
        const auto& needle = frObj["speedo_needle"]["frame"];
        speedoDialRect = sf::IntRect({ dial["x"].get<int>(), dial["y"].get<int>() }, { dial["w"].get<int>(), dial["h"].get<int>() });
        speedoNeedleRect = sf::IntRect({ needle["x"].get<int>(), needle["y"].get<int>() }, { needle["w"].get<int>(), needle["h"].get<int>() });
    }

    if (!hudTexture.loadFromFile("Assets/UI/hud_out/patient_hud.png"))
        return false;
    hudTexture.setSmooth(false);
    {
        std::ifstream f("Assets/UI/hud_out/patient_hud.json");
        if (!f) return false;
        nlohmann::json hj = nlohmann::json::parse(f);
        const auto& frObj = hj["frames"];
        auto rectOf = [&](const std::string& k) {
            const auto& fr = frObj[k]["frame"];
            return sf::IntRect({ fr["x"].get<int>(), fr["y"].get<int>() }, { fr["w"].get<int>(), fr["h"].get<int>() });
        };
        hudHealthFrameRect = rectOf("hud_health_frame");
        hudHealthFillRect = rectOf("hud_health_fill");
        hudTimerFrameRect = rectOf("hud_timer_frame");
        hudColonRect = rectOf("digit_colon");
        for (int d = 0; d < 10; ++d)
            hudDigitRects[d] = rectOf("digit_" + std::to_string(d));
    }

    if (!shiftHudTexture.loadFromFile("Assets/UI/out/shift_hud.png"))
        return false;
    shiftHudTexture.setSmooth(false);
    {
        std::ifstream f("Assets/UI/out/shift_hud.json");
        if (!f) return false;
        nlohmann::json shj = nlohmann::json::parse(f);
        const auto& frObj = shj["frames"];
        auto rectOf = [&](const std::string& k) {
            const auto& fr = frObj[k]["frame"];
            return sf::IntRect({ fr["x"].get<int>(), fr["y"].get<int>() }, { fr["w"].get<int>(), fr["h"].get<int>() });
        };
        hudScoreboardFrameRect = rectOf("hud_scoreboard_frame");
        hudTurboFrameRect = rectOf("hud_turbo_frame");
        hudTurboFillRect = rectOf("hud_turbo_fill");
    }

    if (!markersTexture.loadFromFile("Assets/UI/out/race_markers.png"))
        return false;
    markersTexture.setSmooth(false);
    {
        std::ifstream f("Assets/UI/out/race_markers.json");
        if (!f) return false;
        nlohmann::json mj = nlohmann::json::parse(f);
        const auto& frObj = mj["frames"];
        auto rectOf = [&](const std::string& k) {
            const auto& fr = frObj[k]["frame"];
            return sf::IntRect({ fr["x"].get<int>(), fr["y"].get<int>() }, { fr["w"].get<int>(), fr["h"].get<int>() });
        };
        pickupMarkerRect = rectOf("pickup_marker");
        dropoffMarkerRect = rectOf("dropoff_marker");
        waypointPickupRect = rectOf("waypoint_pickup");
        waypointDropoffRect = rectOf("waypoint_dropoff");
        waypointRivalRect = rectOf("waypoint_rival");
    }

    if (!menuBgTexture.loadFromFile("Assets/UI/menu_out/menu_screen.png"))
        return false;
    menuBgTexture.setSmooth(false);

    if (!menuAmbTexture.loadFromFile("Assets/UI/menu_out/ambulance.png"))
        return false;
    menuAmbTexture.setSmooth(false);

    if (!menuUiTexture.loadFromFile("Assets/UI/menu_out/ui_kit.png"))
        return false;
    menuUiTexture.setSmooth(false);
    {
        std::ifstream f("Assets/UI/menu_out/ui_kit.json");
        if (!f) return false;
        nlohmann::json uj = nlohmann::json::parse(f);
        const auto& frObj = uj["frames"];
        auto rectOf = [&](const std::string& k) {
            const auto& fr = frObj[k]["frame"];
            return sf::IntRect({ fr["x"].get<int>(), fr["y"].get<int>() }, { fr["w"].get<int>(), fr["h"].get<int>() });
        };
        menuBtnPlayRect = rectOf("btn_play");
        menuBtnScoresRect = rectOf("btn_scores");
        menuSirenCursorRects[0] = rectOf("siren_icon_0");
        menuSirenCursorRects[1] = rectOf("siren_icon_1");
    }

    loadHighScores();

    if (!countdownTexture.loadFromFile("Assets/UI/countdown_out/countdown_kit.png"))
        return false;
    countdownTexture.setSmooth(false);
    {
        std::ifstream f("Assets/UI/countdown_out/countdown_kit.json");
        if (!f) return false;
        nlohmann::json cj = nlohmann::json::parse(f);
        const auto& frObj = cj["frames"];
        const std::array<const char*, 4> keys = { "cd_3", "cd_2", "cd_1", "cd_go" };
        for (std::size_t i = 0; i < keys.size(); ++i) {
            const auto& fr = frObj[keys[i]]["frame"];
            countdownRects[i] = sf::IntRect(
                { fr["x"].get<int>(), fr["y"].get<int>() },
                { fr["w"].get<int>(), fr["h"].get<int>() }
            );
        }
    }

    if (!resultsTexture.loadFromFile("Assets/UI/results_out/results_kit.png"))
        return false;
    resultsTexture.setSmooth(false);
    {
        std::ifstream f("Assets/UI/results_out/results_kit.json");
        if (!f) return false;
        nlohmann::json rj = nlohmann::json::parse(f);
        const auto& frObj = rj["frames"];
        auto rectOf = [&](const std::string& k) {
            const auto& fr = frObj[k]["frame"];
            return sf::IntRect({ fr["x"].get<int>(), fr["y"].get<int>() }, { fr["w"].get<int>(), fr["h"].get<int>() });
        };
        resultsPanelRect = rectOf("results_panel");
        resultsBannerRects[0] = rectOf("banner_victory");
        resultsBannerRects[1] = rectOf("banner_draw");
        resultsBannerRects[2] = rectOf("banner_defeat");
        resultsRankRects[0] = rectOf("rank_s");
        resultsRankRects[1] = rectOf("rank_a");
        resultsRankRects[2] = rectOf("rank_b");
        resultsRankRects[3] = rectOf("rank_c");
    }

    if (!world.init())
        return false;

    if (!traffic.init("city_map_60x45_sky.json", world.getColliders()))
        return false;

    hasUiFont = uiFont.openFromFile("C:/Windows/Fonts/consola.ttf")
        || uiFont.openFromFile("C:/Windows/Fonts/arial.ttf");

    if (sf::Shader::isAvailable()) {
        static constexpr const char* vignetteFrag = R"glsl(
            uniform vec2 u_resolution;
            uniform float u_intensity;
            uniform float u_time;

            void main()
            {
                vec2 uv = gl_FragCoord.xy / u_resolution;
                vec2 centered = (uv - vec2(0.5)) * vec2(1.15, 1.0);
                float dist = length(centered) * 1.4142;
                float vig = smoothstep(0.42, 1.12, dist);
                float pulse = 0.85 + 0.15 * sin(u_time * 9.0);
                float alpha = clamp(vig * u_intensity * pulse * 0.78, 0.0, 0.82);
                gl_FragColor = vec4(0.86, 0.05, 0.10, alpha);
            }
        )glsl";
        hasVignetteShader = vignetteShader.loadFromMemory(vignetteFrag, sf::Shader::Type::Fragment);
    }

    if (!highScoresTexture.loadFromFile("Assets/UI/highscores_out/sprites/highscores_panel.png"))
        return false;
    highScoresTexture.setSmooth(false);

    view = sf::View(sf::FloatRect({ 0.0f, 0.0f }, { Constants::WIN_W, Constants::WIN_H }));
    uiView = sf::View(sf::FloatRect({ 0.0f, 0.0f }, { Constants::WIN_W, Constants::WIN_H }));
    applyViewport();
    resetRun();
    return true;
}

void Game::spawnCall(unsigned int seedOffset)
{
    std::vector<sf::Vector2f> avoid;
    avoid.push_back(world.getHospitalErPosPx());
    if (amb.has_value())
        avoid.push_back(amb->getPositionPixels());
    for (const auto& c : activeCalls)
        avoid.push_back(c.posPx);

    const unsigned int callIdx = nextCallId++;
    const unsigned int roll = (runIndex * 37u + callIdx * 13u + seedOffset * 7u) % 10u;
    const bool codeRed = (shiftTimeLeft <= 60.0f) ? (roll < 6u)
        : (shiftTimeLeft <= 120.0f) ? (roll < 4u)
        : (roll < 2u);

    EmergencyCall c;
    c.id = callIdx;
    c.posPx = traffic.pickPickupSpot(runIndex * 97u + callIdx * 31u + seedOffset, avoid);
    c.tier = codeRed ? CallTier::CodeRed : CallTier::Standard;
    c.maxTime = codeRed ? 35.0f : 45.0f;
    c.timeLeft = c.maxTime;
    activeCalls.push_back(c);
}

void Game::resetRun()
{
    ++runIndex;
    amb.emplace(playerTexture, world.getAmbStartMeters(), -Constants::PI / 2.0f);
    amb->setSirenAssets(&sirenTexture, sirenFrames);
    amb->setTurboAssets(&turboTexture, turboFrames);
    speedoDisplayMps = 0.0f;
    shiftTimeLeft = shiftMaxTime;
    patientHealth = 100.0f;
    effects = TireEffects();
    rivalEffects = TireEffects();

    shiftPhase = ShiftPhase::Active;
    playerState = UnitState::Empty;
    playerStateTimer = 0.0f;
    carriedTier = CallTier::Standard;
    playerDeliveries = 0;

    activeCalls.clear();
    nextCallId = 1;
    spawnCall(0);
    spawnCall(1);
    spawnCall(2);

    rivalPosPx = world.getHospitalErPosPx();
    rivalDirX = 1;
    rivalDirY = 0;
    rivalAngle = 0.0f;
    rivalState = UnitState::Empty;
    rivalStateTimer = 0.0f;
    rivalTargetCallId = 0;
    rivalCarriedTier = CallTier::Standard;
    rivalDeliveries = 0;
    rivalScore = 0;
    rivalHealth = 100.0f;
    rivalHitCooldown = 0.0f;
    rivalLimpMode = false;

    cleanDriveTimer = 0.0f;
    hitCooldown = 0.0f;
    shakeTimer = 0.0f;
    beaconPulse = 0.0f;
    flowMultiplier = 1;
    bestFlow = 1;
    score = 0;
    finalRank = 'B';
    highScoreRecordedForRun = false;
    editingHighScoreName = false;
    worldPopups.clear();
    wasBoostingPrev = false;
    if (playerNameInput.empty())
        playerNameInput = "BAI";
    startCountdownTimer = 3.6f;
    statusBanner = "SHIFT START: DELIVER MORE PATIENTS THAN Kamote_Driver69!";
    statusBannerTimer = 3.2f;
}

void Game::run()
{
    sf::Clock clock;
    float accumulator = 0.0f;

    while (window.isOpen())
    {
        float frameTime = std::min(clock.restart().asSeconds(), Constants::MAX_FRAME_TIME);

        processEvents();
        if (appState == AppState::Playing && startCountdownTimer <= 0.9f)
            amb->handleInput();

        accumulator += frameTime;
        while (accumulator >= Constants::FIXED_DT)
        {
            update(Constants::FIXED_DT);
            accumulator -= Constants::FIXED_DT;
        }

        render();
    }
}

void Game::processEvents()
{
    const sf::FloatRect playBtnBounds({ 28.0f * 4.0f, 86.0f * 4.0f }, { 98.0f * 4.0f, 19.0f * 4.0f });
    const sf::FloatRect scoresBtnBounds({ 28.0f * 4.0f, 108.0f * 4.0f }, { 98.0f * 4.0f, 19.0f * 4.0f });

    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F11 || (key->code == sf::Keyboard::Key::Enter && key->alt)) {
                toggleBorderlessFullscreen();
                continue;
            }
        }

        if (appState == AppState::MainMenu) {
            if (transitionState != TransitionState::None)
                continue;
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (showingHighScores) {
                    if (key->code == sf::Keyboard::Key::Escape || key->code == sf::Keyboard::Key::Enter || key->code == sf::Keyboard::Key::Space)
                        showingHighScores = false;
                } else {
                    if (key->code == sf::Keyboard::Key::W || key->code == sf::Keyboard::Key::Up
                        || key->code == sf::Keyboard::Key::S || key->code == sf::Keyboard::Key::Down) {
                        menuSelectedIndex = 1 - menuSelectedIndex;
                    } else if (key->code == sf::Keyboard::Key::Enter || key->code == sf::Keyboard::Key::Space) {
                        activateMenuSelection();
                    } else if (key->code == sf::Keyboard::Key::Escape) {
                        window.close();
                    }
                }
            } else if (const auto* move = event->getIf<sf::Event::MouseMoved>()) {
                if (!showingHighScores) {
                    const sf::Vector2f mp = window.mapPixelToCoords(move->position, uiView);
                    if (playBtnBounds.contains(mp))
                        menuSelectedIndex = 0;
                    else if (scoresBtnBounds.contains(mp))
                        menuSelectedIndex = 1;
                }
            } else if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (click->button == sf::Mouse::Button::Left) {
                    if (showingHighScores) {
                        showingHighScores = false;
                    } else {
                        const sf::Vector2f mp = window.mapPixelToCoords(click->position, uiView);
                        if (playBtnBounds.contains(mp)) {
                            menuSelectedIndex = 0;
                            activateMenuSelection();
                        } else if (scoresBtnBounds.contains(mp)) {
                            menuSelectedIndex = 1;
                            activateMenuSelection();
                        }
                    }
                }
            }
            continue;
        }

        if (shiftPhase == ShiftPhase::Finished && editingHighScoreName) {
            if (const auto* textEvt = event->getIf<sf::Event::TextEntered>()) {
                const std::uint32_t u = textEvt->unicode;
                if (u == 8) {
                    if (!playerNameInput.empty())
                        playerNameInput.pop_back();
                } else if (u >= 32 && u < 127 && playerNameInput.size() < 10) {
                    char c = static_cast<char>(u);
                    if (c >= 'a' && c <= 'z')
                        c = static_cast<char>(c - 'a' + 'A');
                    if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-')
                        playerNameInput.push_back(c);
                }
            }
        }

        if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
            if (shiftPhase == ShiftPhase::Finished && editingHighScoreName && key->code == sf::Keyboard::Key::Enter) {
                const std::string finalName = playerNameInput.empty() ? "BAI" : playerNameInput;
                saveHighScore(finalName, score, playerDeliveries, finalRank);
                highScoreRecordedForRun = true;
                editingHighScoreName = false;
            } else if (key->code == sf::Keyboard::Key::Escape) {
                if (shiftPhase == ShiftPhase::Finished && !highScoreRecordedForRun) {
                    const std::string finalName = playerNameInput.empty() ? "BAI" : playerNameInput;
                    saveHighScore(finalName, score, playerDeliveries, finalRank);
                    highScoreRecordedForRun = true;
                    editingHighScoreName = false;
                }
                appState = AppState::MainMenu;
                showingHighScores = false;
            } else if (key->code == sf::Keyboard::Key::R) {
                if (shiftPhase == ShiftPhase::Finished && !highScoreRecordedForRun) {
                    const std::string finalName = playerNameInput.empty() ? "BAI" : playerNameInput;
                    saveHighScore(finalName, score, playerDeliveries, finalRank);
                    highScoreRecordedForRun = true;
                    editingHighScoreName = false;
                }
                resetRun();
            } else if (key->code == sf::Keyboard::Key::L || key->code == sf::Keyboard::Key::F) {
                amb->toggleSiren();
            }
        }
    }
}

void Game::update(float dt)
{
    constexpr float TRANSITION_OUT_DUR = 0.65f;
    constexpr float TRANSITION_IN_DUR = 0.45f;

    if (transitionState == TransitionState::MenuToGameOut) {
        menuAnimTimer += dt;
        transitionTimer += dt;
        if (transitionTimer >= TRANSITION_OUT_DUR) {
            resetRun();
            appState = AppState::Playing;
            transitionState = TransitionState::MenuToGameIn;
            transitionTimer = 0.0f;
        }
        return;
    }

    if (transitionState == TransitionState::MenuToGameIn) {
        transitionTimer += dt;
        if (transitionTimer >= TRANSITION_IN_DUR) {
            transitionState = TransitionState::None;
            transitionTimer = 0.0f;
        }
    }

    if (appState == AppState::MainMenu) {
        menuAnimTimer += dt;
        return;
    }

    beaconPulse += dt;
    if (startCountdownTimer > 0.0f && transitionState == TransitionState::None) {
        startCountdownTimer = std::max(0.0f, startCountdownTimer - dt);
        if (startCountdownTimer > 0.9f)
            return;
    }
    if (statusBannerTimer > 0.0f)
        statusBannerTimer = std::max(0.0f, statusBannerTimer - dt);
    if (hitCooldown > 0.0f)
        hitCooldown = std::max(0.0f, hitCooldown - dt);
    if (rivalHitCooldown > 0.0f)
        rivalHitCooldown = std::max(0.0f, rivalHitCooldown - dt);
    if (shakeTimer > 0.0f)
        shakeTimer = std::max(0.0f, shakeTimer - dt);

    const bool playerDriving = (shiftPhase == ShiftPhase::Active)
        && (playerState == UnitState::Empty || playerState == UnitState::Carrying);
    if (playerDriving) {
        amb->update(dt);
        const bool boostingNow = amb->isBoosting();
        if (boostingNow && !wasBoostingPrev) {
            spawnPopup("TURBO!", amb->getPositionPixels() + sf::Vector2f(0.0f, -38.0f), sf::Color(89, 235, 255), 18);
        }
        wasBoostingPrev = boostingNow;
    } else {
        wasBoostingPrev = false;
    }

    for (auto it = worldPopups.begin(); it != worldPopups.end(); ) {
        it->life -= dt;
        it->posPx.y -= 48.0f * dt;
        if (it->life <= 0.0f)
            it = worldPopups.erase(it);
        else
            ++it;
    }

    const float wallImpact = amb->resolveCollision(world.getColliders(), world.getBounds());
    traffic.update(dt, amb->getPositionPixels(), amb->isSirenEnabled());
    auto vehColliders = traffic.getVehicleColliders();
    const bool rivalOnRoad = (shiftPhase == ShiftPhase::Active)
        && (rivalState == UnitState::Empty || rivalState == UnitState::Carrying);
    if (rivalOnRoad) {
        vehColliders.push_back(sf::FloatRect({ rivalPosPx.x - 24.0f, rivalPosPx.y - 24.0f }, { 48.0f, 48.0f }));
    }
    const float vehImpact = amb->resolveCollision(vehColliders, world.getBounds());
    const float maxImpact = std::max(wallImpact, vehImpact);
    world.update(dt, amb->getPositionPixels());

    const float targetSpeed = amb->getSpeedMetersPerSec();
    speedoDisplayMps += (targetSpeed - speedoDisplayMps) * std::min(1.0f, 10.0f * dt);

    if (playerDriving) {
        const int nearMisses = traffic.collectNearMisses(amb->getPositionPixels(), targetSpeed);
        if (nearMisses > 0) {
            amb->addBoost(20.0f * nearMisses);
            flowMultiplier = std::min(4, flowMultiplier + nearMisses);
            bestFlow = std::max(bestFlow, flowMultiplier);
            score += 150 * nearMisses * flowMultiplier;
            const int pts = 150 * nearMisses * flowMultiplier;
            statusBanner = "NEAR MISS! +" + std::to_string(pts) + " (" + std::to_string(flowMultiplier) + "x)";
            statusBannerTimer = 1.4f;
            spawnPopup("+" + std::to_string(pts) + " NEAR MISS!", amb->getPositionPixels() + sf::Vector2f(0.0f, -42.0f), sf::Color(255, 215, 95), 16);
        }
    }

    if (maxImpact > 4.5f && hitCooldown <= 0.0f) {
        hitCooldown = 0.5f;
        cleanDriveTimer = 0.0f;
        flowMultiplier = 1;
        shakeTimer = 0.25f;
        const int penalty = std::clamp(static_cast<int>(maxImpact * 15.0f), 50, 250);
        score -= penalty;
        spawnPopup("-" + std::to_string(penalty) + " CRASH!", amb->getPositionPixels() + sf::Vector2f(0.0f, -40.0f), sf::Color(255, 95, 100), 16);
        if (playerState == UnitState::Carrying) {
            const float dmg = std::clamp(maxImpact * 0.75f, 4.0f, 16.0f);
            patientHealth = std::max(0.0f, patientHealth - dmg);
            if (patientHealth <= 0.0f) {
                amb->setLimpMode(true);
                statusBanner = "CRITICAL: LIMP MODE! -" + std::to_string(penalty) + " PTS";
                statusBannerTimer = 2.5f;
            } else {
                statusBanner = "CRASH! -" + std::to_string(penalty) + " PTS  -" + std::to_string(static_cast<int>(std::round(dmg))) + "% HP";
                statusBannerTimer = 1.6f;
            }
        } else {
            statusBanner = "CRASH! -" + std::to_string(penalty) + " PTS";
            statusBannerTimer = 1.4f;
        }
    } else if (playerState == UnitState::Carrying && patientHealth > 0.0f) {
        cleanDriveTimer += dt;
        if (cleanDriveTimer >= 5.0f) {
            patientHealth = std::min(100.0f, patientHealth + 0.5f * dt);
        }
    }

    bool rivalDrifting = false;

    if (shiftPhase == ShiftPhase::Active) {
        const float prevTime = shiftTimeLeft;
        shiftTimeLeft = std::max(0.0f, shiftTimeLeft - dt);

        if (prevTime > 120.0f && shiftTimeLeft <= 120.0f) {
            statusBanner = "RUSH HOUR! MORE CODE RED CALLS!";
            statusBannerTimer = 3.0f;
        } else if (prevTime > 60.0f && shiftTimeLeft <= 60.0f) {
            statusBanner = "FINAL MINUTE: CODE RED SURGE (1.5x PTS)!";
            statusBannerTimer = 3.2f;
        }

        for (auto it = activeCalls.begin(); it != activeCalls.end(); ) {
            it->timeLeft -= dt;
            if (it->timeLeft <= 0.0f)
                it = activeCalls.erase(it);
            else
                ++it;
        }
        unsigned int spawnSalt = 0;
        while (activeCalls.size() < 3) {
            spawnCall(spawnSalt++);
        }

        const sf::Vector2f ambPos = amb->getPositionPixels();
        const sf::Vector2f erPos = world.getHospitalErPosPx();

        if (playerState == UnitState::Empty) {
            for (auto it = activeCalls.begin(); it != activeCalls.end(); ++it) {
                const float d = std::hypot(ambPos.x - it->posPx.x, ambPos.y - it->posPx.y);
                if (d < 78.0f) {
                    carriedTier = it->tier;
                    activeCalls.erase(it);
                    patientHealth = 100.0f;
                    if (carriedTier == CallTier::CodeRed) {
                        spawnPopup("CODE RED!", ambPos + sf::Vector2f(0.0f, -46.0f), sf::Color(255, 75, 85), 20);
                    }
                    cleanDriveTimer = 0.0f;
                    amb->setLimpMode(false);
                    playerState = UnitState::Loading;
                    playerStateTimer = 0.8f;
                    statusBanner = (carriedTier == CallTier::CodeRed)
                        ? "CODE RED LOADED! RUSH TO ER!"
                        : "PATIENT LOADED! HEAD TO ER!";
                    statusBannerTimer = 2.0f;
                    break;
                }
            }
        } else if (playerState == UnitState::Loading) {
            playerStateTimer -= dt;
            if (playerStateTimer <= 0.0f) {
                playerState = UnitState::Carrying;
            }
        } else if (playerState == UnitState::Carrying) {
            const float drainRate = (carriedTier == CallTier::CodeRed) ? 0.6f : 0.3f;
            patientHealth = std::max(0.0f, patientHealth - drainRate * dt);
            if (patientHealth <= 0.0f && !amb->isLimpMode()) {
                amb->setLimpMode(true);
                statusBanner = "CRITICAL: LIMP MODE (60% POWER)!";
                statusBannerTimer = 2.5f;
            }

            const float erDist = std::hypot(ambPos.x - erPos.x, ambPos.y - erPos.y);
            if (erDist < 84.0f) {
                playerState = UnitState::Unloading;
                playerStateTimer = 0.6f;
            }
        } else if (playerState == UnitState::Unloading) {
            playerStateTimer -= dt;
            if (playerStateTimer <= 0.0f) {
                const int delivPts = (carriedTier == CallTier::CodeRed) ? 2 : 1;
                playerDeliveries += delivPts;
                const float surgeMult = (shiftTimeLeft <= 60.0f) ? 1.5f : 1.0f;
                const int baseScore = (carriedTier == CallTier::CodeRed) ? 1500 : 1000;
                const int earned = static_cast<int>((baseScore + patientHealth * 20.0f) * surgeMult);
                score += earned;
                amb->addBoost(15.0f);
                amb->setLimpMode(false);
                patientHealth = 100.0f;
                playerState = UnitState::Empty;
                statusBanner = "DELIVERED +" + std::to_string(delivPts) + "! (BAI " + std::to_string(playerDeliveries) + " - " + std::to_string(rivalDeliveries) + " Kamote_Driver69)";
                statusBannerTimer = 2.6f;
                spawnPopup("DELIVERED +" + std::to_string(delivPts) + "!", ambPos + sf::Vector2f(0.0f, -48.0f), sf::Color(89, 235, 135), 18);
            }
        }

        const float baseRivalSpeed = (shiftTimeLeft <= 60.0f) ? 330.0f
            : (shiftTimeLeft <= 120.0f) ? 305.0f
            : 280.0f;
        const float rivalSpeed = baseRivalSpeed * (rivalLimpMode ? 0.6f : 1.0f);
        bool rivalCrashed = false;

        if (rivalState == UnitState::Empty) {

            auto targetIt = std::find_if(activeCalls.begin(), activeCalls.end(), [&](const EmergencyCall& c) {
                return c.id == rivalTargetCallId;
            });
            if (targetIt == activeCalls.end() && !activeCalls.empty()) {
                float bestScore = 1e18f;
                for (auto it = activeCalls.begin(); it != activeCalls.end(); ++it) {
                    const float d = std::hypot(it->posPx.x - rivalPosPx.x, it->posPx.y - rivalPosPx.y);
                    const float priorityBias = (it->tier == CallTier::CodeRed) ? -250.0f : 0.0f;
                    if (d + priorityBias < bestScore) {
                        bestScore = d + priorityBias;
                        targetIt = it;
                    }
                }
                if (targetIt != activeCalls.end())
                    rivalTargetCallId = targetIt->id;
            }

            if (targetIt != activeCalls.end()) {
                rivalPosPx = traffic.stepRivalOnRoads(rivalPosPx, targetIt->posPx, rivalSpeed, dt, rivalDirX, rivalDirY, rivalAngle, ambPos, &rivalCrashed, &rivalDrifting);
                const float rDist = std::hypot(rivalPosPx.x - targetIt->posPx.x, rivalPosPx.y - targetIt->posPx.y);
                if (rDist < 72.0f) {
                    rivalCarriedTier = targetIt->tier;
                    activeCalls.erase(targetIt);
                    rivalTargetCallId = 0;
                    rivalHealth = 100.0f;
                    rivalLimpMode = false;
                    rivalState = UnitState::Loading;
                    rivalStateTimer = 1.2f;
                    if (statusBannerTimer <= 0.0f) {
                        statusBanner = "Kamote_Driver69 CLAIMED A CALL!";
                        statusBannerTimer = 1.8f;
                    }
                }
            }
        } else if (rivalState == UnitState::Loading) {
            rivalStateTimer -= dt;
            if (rivalStateTimer <= 0.0f) {
                rivalState = UnitState::Carrying;
            }
        } else if (rivalState == UnitState::Carrying) {
            const float drainRate = (rivalCarriedTier == CallTier::CodeRed) ? 0.6f : 0.3f;
            rivalHealth = std::max(0.0f, rivalHealth - drainRate * dt);
            if (rivalHealth <= 0.0f)
                rivalLimpMode = true;

            rivalPosPx = traffic.stepRivalOnRoads(rivalPosPx, erPos, rivalSpeed, dt, rivalDirX, rivalDirY, rivalAngle, ambPos, &rivalCrashed, &rivalDrifting);
            const float erDist = std::hypot(rivalPosPx.x - erPos.x, rivalPosPx.y - erPos.y);
            if (erDist < 80.0f) {
                rivalState = UnitState::Unloading;
                rivalStateTimer = 0.8f;
            }
        } else if (rivalState == UnitState::Unloading) {
            rivalStateTimer -= dt;
            if (rivalStateTimer <= 0.0f) {
                const int delivPts = (rivalCarriedTier == CallTier::CodeRed) ? 2 : 1;
                rivalDeliveries += delivPts;
                const float surgeMult = (shiftTimeLeft <= 60.0f) ? 1.5f : 1.0f;
                const int baseScore = (rivalCarriedTier == CallTier::CodeRed) ? 1500 : 1000;
                rivalScore += static_cast<int>((baseScore + rivalHealth * 20.0f) * surgeMult);
                rivalHealth = 100.0f;
                rivalLimpMode = false;
                rivalState = UnitState::Empty;
                if (statusBannerTimer <= 0.0f) {
                    statusBanner = "Kamote_Driver69 DELIVERED! (BAI " + std::to_string(playerDeliveries) + " - " + std::to_string(rivalDeliveries) + " Kamote_Driver69)";
                    statusBannerTimer = 2.0f;
                }
            }
        }

        if (rivalCrashed && rivalHitCooldown <= 0.0f) {
            rivalHitCooldown = 0.6f;
            rivalScore -= 100;
            if (rivalState == UnitState::Carrying) {
                rivalHealth = std::max(0.0f, rivalHealth - 10.0f);
                if (rivalHealth <= 0.0f)
                    rivalLimpMode = true;
            }
            if (statusBannerTimer <= 0.0f) {
                statusBanner = "Kamote_Driver69 CRASHED! -100 PTS";
                statusBannerTimer = 1.6f;
            }
        }

        if (shiftTimeLeft <= 0.0f) {
            shiftPhase = ShiftPhase::Finished;
            if (playerDeliveries > rivalDeliveries && playerDeliveries >= 5)
                finalRank = 'S';
            else if (playerDeliveries > rivalDeliveries)
                finalRank = 'A';
            else if (playerDeliveries == rivalDeliveries)
                finalRank = 'B';
            else
                finalRank = 'C';
            if (!highScoreRecordedForRun) {
                if (score > 0)
                    editingHighScoreName = true;
                else
                    highScoreRecordedForRun = true;
            }
        }
    }

    sf::Vector2f wl = amb->wheelPos(1.45f, -0.85f);
    sf::Vector2f wr = amb->wheelPos(1.45f, 0.85f);
    effects.update(dt, amb->isSkidding(), wl, wr);

    {
        const sf::Vector2f rf(std::cos(rivalAngle), std::sin(rivalAngle));
        const sf::Vector2f rr(-rf.y, rf.x);
        const sf::Vector2f rwl = rivalPosPx - rf * 29.0f - rr * 17.0f;
        const sf::Vector2f rwr = rivalPosPx - rf * 29.0f + rr * 17.0f;
        rivalEffects.update(dt, rivalDrifting, rwl, rwr);
    }
}

void Game::render()
{
    if (appState == AppState::MainMenu) {
        renderMainMenu();
        window.display();
        return;
    }

    const sf::Vector2f ambPos = amb->getPositionPixels();
    const sf::FloatRect wb = world.getBounds();
    const float halfW = Constants::WIN_W * 0.5f;
    const float halfH = Constants::WIN_H * 0.5f;
    sf::Vector2f camCenter(
        std::floor(std::clamp(ambPos.x, wb.position.x + halfW - 80.0f, wb.position.x + wb.size.x - halfW + 80.0f)),
        std::floor(std::clamp(ambPos.y, wb.position.y + halfH - 80.0f, wb.position.y + wb.size.y - halfH + 80.0f))
    );
    if (shakeTimer > 0.0f) {
        camCenter.x += std::sin(beaconPulse * 55.0f) * 6.0f;
        camCenter.y += std::cos(beaconPulse * 63.0f) * 6.0f;
    }

    view.setCenter(camCenter);
    window.setView(view);

    window.clear(sf::Color(35, 37, 44));

    world.draw(window, ambPos.y);
    traffic.drawSignals(window);

    if (shiftPhase == ShiftPhase::Active) {
        const float pulseScale = 2.15f + 0.2f * std::sin(beaconPulse * 6.0f);
        if (playerState == UnitState::Empty || playerState == UnitState::Loading) {
            for (const auto& call : activeCalls) {
                sf::Sprite padSpr(markersTexture, pickupMarkerRect);
                padSpr.setOrigin({ pickupMarkerRect.size.x * 0.5f, pickupMarkerRect.size.y * 0.5f });
                padSpr.setScale({ pulseScale, pulseScale });
                padSpr.setPosition(call.posPx);
                if (call.tier == CallTier::CodeRed)
                    padSpr.setColor(sf::Color(255, 95, 95));
                window.draw(padSpr);
            }
        } else {
            sf::Sprite padSpr(markersTexture, dropoffMarkerRect);
            padSpr.setOrigin({ dropoffMarkerRect.size.x * 0.5f, dropoffMarkerRect.size.y * 0.5f });
            padSpr.setScale({ pulseScale, pulseScale });
            padSpr.setPosition(world.getHospitalErPosPx());
            window.draw(padSpr);
        }
    }

    traffic.drawPedestrians(window);
    effects.drawSkids(window);
    rivalEffects.drawSkids(window);
    traffic.drawVehicles(window);

    if (shiftPhase == ShiftPhase::Active) {
        sf::Sprite rivalSpr(rivalTexture);
        const sf::FloatRect rb = rivalSpr.getLocalBounds();
        rivalSpr.setOrigin({ rb.size.x * 0.5f, rb.size.y * 0.5f });
        const float rScale = (3.8f * Constants::PIXELS_PER_METER) / rb.size.y;
        rivalSpr.setScale({ rScale, rScale });
        rivalSpr.setRotation(sf::radians(rivalAngle) + sf::degrees(90.0f));

        sf::Sprite rivalShadow = rivalSpr;
        rivalShadow.setColor(sf::Color(10, 12, 18, 90));
        rivalShadow.setPosition({ rivalPosPx.x + 5.0f, rivalPosPx.y + 6.0f });
        window.draw(rivalShadow);

        rivalSpr.setPosition(rivalPosPx);
        window.draw(rivalSpr);

        const float pulse = std::abs(std::sin(beaconPulse * 14.0f));
        sf::RenderStates addStates;
        addStates.blendMode = sf::BlendAdd;
        const sf::Vector2f rf(std::cos(rivalAngle), std::sin(rivalAngle));
        sf::Sprite amberGlow(sirenTexture, sirenFrames[0]);
        amberGlow.setOrigin({ sirenFrames[0].size.x * 0.5f, sirenFrames[0].size.y * 0.5f });
        amberGlow.setScale({ 2.4f, 2.4f });
        amberGlow.setColor(sf::Color(255, 190, 50, static_cast<std::uint8_t>(90 + 130 * pulse)));
        amberGlow.setPosition(rivalPosPx + rf * 6.0f);
        window.draw(amberGlow, addStates);
    }

    amb->draw(window);
    effects.drawSmoke(window);
    rivalEffects.drawSmoke(window);
    world.drawOverlay(window, ambPos.y);

    if (hasUiFont) {
        for (const auto& pop : worldPopups) {
            const float alphaRatio = std::clamp(pop.life / pop.maxLife, 0.0f, 1.0f);
            const std::uint8_t a = static_cast<std::uint8_t>(alphaRatio * 255.0f);
            sf::Text txt(uiFont, pop.text, pop.size);
            const sf::FloatRect tb = txt.getLocalBounds();
            txt.setOrigin({ tb.position.x + tb.size.x * 0.5f, tb.position.y + tb.size.y * 0.5f });
            txt.setPosition(pop.posPx);
            txt.setFillColor(sf::Color(pop.color.r, pop.color.g, pop.color.b, a));
            txt.setOutlineThickness(2.0f);
            txt.setOutlineColor(sf::Color(12, 14, 24, a));
            window.draw(txt);
        }
    }

    window.setView(uiView);

    if (hasVignetteShader && shiftPhase == ShiftPhase::Active) {
        const float crashIntensity = std::clamp(shakeTimer / 0.25f, 0.0f, 1.0f) * 0.9f;
        float lowHpIntensity = 0.0f;
        if ((playerState == UnitState::Carrying || playerState == UnitState::Unloading) && patientHealth < 35.0f) {
            const float severity = std::clamp((35.0f - patientHealth) / 35.0f, 0.0f, 1.0f);
            lowHpIntensity = severity * (0.45f + 0.45f * std::abs(std::sin(beaconPulse * 5.0f)));
        }
        const float vignetteIntensity = std::max(crashIntensity, lowHpIntensity);
        if (vignetteIntensity > 0.01f) {
            const sf::Vector2u ws = window.getSize();
            vignetteShader.setUniform("u_resolution", sf::Glsl::Vec2(static_cast<float>(ws.x), static_cast<float>(ws.y)));
            vignetteShader.setUniform("u_intensity", vignetteIntensity);
            vignetteShader.setUniform("u_time", beaconPulse);
            sf::RectangleShape vigRect({ Constants::WIN_W, Constants::WIN_H });
            sf::RenderStates vigStates;
            vigStates.shader = &vignetteShader;
            window.draw(vigRect, vigStates);
        }
    }
    const sf::Vector2f hudPos(Constants::WIN_W - 64.0f, Constants::WIN_H - 64.0f);

    sf::Sprite dialSpr(speedoTexture, speedoDialRect);
    dialSpr.setOrigin({ speedoDialRect.size.x * 0.5f, speedoDialRect.size.y * 0.5f });
    dialSpr.setScale({ 2.0f, 2.0f });
    dialSpr.setPosition(hudPos);
    window.draw(dialSpr);

    const float speedRatio = std::clamp(speedoDisplayMps / 32.0f, 0.0f, 1.0f);
    const float needleDeg = -135.0f + speedRatio * 270.0f;
    sf::Sprite needleSpr(speedoTexture, speedoNeedleRect);
    needleSpr.setOrigin({ speedoNeedleRect.size.x * 0.5f, speedoNeedleRect.size.y * 0.5f });
    needleSpr.setScale({ 2.0f, 2.0f });
    needleSpr.setRotation(sf::degrees(needleDeg));
    needleSpr.setPosition(hudPos);
    window.draw(needleSpr);

    constexpr float hudScale = 2.0f;
    const sf::Vector2f healthPos(16.0f, 16.0f);
    sf::Sprite healthFrame(hudTexture, hudHealthFrameRect);
    healthFrame.setScale({ hudScale, hudScale });
    healthFrame.setPosition(healthPos);
    window.draw(healthFrame);

    const bool carrying = (playerState == UnitState::Carrying || playerState == UnitState::Unloading);
    const float healthRatio = carrying ? std::clamp(patientHealth / 100.0f, 0.0f, 1.0f) : 1.0f;
    const int fillW = static_cast<int>(std::round(hudHealthFillRect.size.x * healthRatio));
    if (fillW > 0) {
        sf::IntRect croppedFill(hudHealthFillRect.position, { fillW, hudHealthFillRect.size.y });
        sf::Sprite healthFill(hudTexture, croppedFill);
        healthFill.setScale({ hudScale, hudScale });
        healthFill.setPosition({ healthPos.x + 16.0f * hudScale, healthPos.y + 4.0f * hudScale });

        sf::Color barColor(65, 215, 110);
        if (!carrying) {
            barColor = sf::Color(80, 95, 115);
        } else if (healthRatio < 0.25f) {
            const bool blink = (std::fmod(shiftTimeLeft * 4.0f, 1.0f) < 0.5f);
            barColor = blink ? sf::Color(245, 55, 65) : sf::Color(180, 35, 45);
        } else if (healthRatio < 0.55f) {
            barColor = sf::Color(245, 190, 55);
        }
        healthFill.setColor(barColor);
        window.draw(healthFill);
    }

    const sf::Vector2f timerPos(std::floor(Constants::WIN_W * 0.5f - (hudTimerFrameRect.size.x * hudScale) * 0.5f), 12.0f);
    sf::Sprite timerFrame(hudTexture, hudTimerFrameRect);
    timerFrame.setScale({ hudScale, hudScale });
    timerFrame.setPosition(timerPos);
    window.draw(timerFrame);

    const int totalSec = static_cast<int>(std::ceil(shiftTimeLeft));
    const int mins = totalSec / 60;
    const int secs = totalSec % 60;
    const sf::Color digitCol = (shiftTimeLeft < 30.0f) ? sf::Color(255, 95, 100) : sf::Color(242, 244, 248);

    const float digitBaseX = timerPos.x + 21.0f * hudScale;
    const float digitBaseY = timerPos.y + 7.0f * hudScale;
    auto drawDigit = [&](int val, float offsetX) {
        sf::Sprite dSpr(hudTexture, hudDigitRects[val % 10]);
        dSpr.setScale({ hudScale, hudScale });
        dSpr.setColor(digitCol);
        dSpr.setPosition({ digitBaseX + offsetX * hudScale, digitBaseY });
        window.draw(dSpr);
    };
    drawDigit(mins / 10, 0.0f);
    drawDigit(mins % 10, 5.0f);

    sf::Sprite colonSpr(hudTexture, hudColonRect);
    colonSpr.setScale({ hudScale, hudScale });
    colonSpr.setColor(digitCol);
    colonSpr.setPosition({ digitBaseX + 10.0f * hudScale, digitBaseY });
    window.draw(colonSpr);

    drawDigit(secs / 10, 13.0f);
    drawDigit(secs % 10, 18.0f);

    if (shiftPhase == ShiftPhase::Active) {
        if (playerState == UnitState::Empty) {
            for (const auto& call : activeCalls) {
                const sf::Vector2f toTarget = call.posPx - ambPos;
                const float distPx = std::hypot(toTarget.x, toTarget.y);
                if (distPx > 140.0f) {
                    const float ang = std::atan2(toTarget.y, toTarget.x);
                    const sf::Vector2f arrowPos(
                        Constants::WIN_W * 0.5f + std::cos(ang) * 260.0f,
                        Constants::WIN_H * 0.5f + std::sin(ang) * 190.0f
                    );
                    sf::Sprite wpSpr(markersTexture, waypointPickupRect);
                    wpSpr.setOrigin({ waypointPickupRect.size.x * 0.5f, waypointPickupRect.size.y * 0.5f });
                    wpSpr.setScale({ 1.75f, 1.75f });
                    wpSpr.setRotation(sf::radians(ang));
                    wpSpr.setPosition(arrowPos);
                    if (call.tier == CallTier::CodeRed)
                        wpSpr.setColor(sf::Color(255, 85, 85));
                    window.draw(wpSpr);
                }
            }
        } else if (playerState == UnitState::Carrying) {
            const sf::Vector2f toTarget = world.getHospitalErPosPx() - ambPos;
            const float distPx = std::hypot(toTarget.x, toTarget.y);
            if (distPx > 140.0f) {
                const float ang = std::atan2(toTarget.y, toTarget.x);
                const sf::Vector2f arrowPos(
                    Constants::WIN_W * 0.5f + std::cos(ang) * 260.0f,
                    Constants::WIN_H * 0.5f + std::sin(ang) * 190.0f
                );
                sf::Sprite wpSpr(markersTexture, waypointDropoffRect);
                wpSpr.setOrigin({ waypointDropoffRect.size.x * 0.5f, waypointDropoffRect.size.y * 0.5f });
                wpSpr.setScale({ 1.75f, 1.75f });
                wpSpr.setRotation(sf::radians(ang));
                wpSpr.setPosition(arrowPos);
                window.draw(wpSpr);
            }
        }

        if (rivalState == UnitState::Empty || rivalState == UnitState::Carrying) {
            const sf::Vector2f toRival = rivalPosPx - ambPos;
            const float rDistPx = std::hypot(toRival.x, toRival.y);
            if (rDistPx > 280.0f) {
                const float rAng = std::atan2(toRival.y, toRival.x);
                const sf::Vector2f rArrowPos(
                    Constants::WIN_W * 0.5f + std::cos(rAng) * 285.0f,
                    Constants::WIN_H * 0.5f + std::sin(rAng) * 208.0f
                );
                sf::Sprite rSpr(markersTexture, waypointRivalRect);
                rSpr.setOrigin({ waypointRivalRect.size.x * 0.5f, waypointRivalRect.size.y * 0.5f });
                rSpr.setScale({ 1.6f, 1.6f });
                rSpr.setRotation(sf::radians(rAng));
                rSpr.setPosition(rArrowPos);
                window.draw(rSpr);
            }
        }
    }

    const sf::Vector2f sbPos(std::floor(Constants::WIN_W * 0.5f - (hudScoreboardFrameRect.size.x * hudScale) * 0.5f), 56.0f);
    {
        sf::Sprite sbSpr(shiftHudTexture, hudScoreboardFrameRect);
        sbSpr.setScale({ hudScale, hudScale });
        sbSpr.setPosition(sbPos);
        window.draw(sbSpr);
    }

    const sf::Vector2f turboPos(Constants::WIN_W - 284.0f, Constants::WIN_H - 48.0f);
    {
        sf::Sprite turboFrame(shiftHudTexture, hudTurboFrameRect);
        turboFrame.setScale({ hudScale, hudScale });
        turboFrame.setPosition(turboPos);
        window.draw(turboFrame);

        const float ratio = std::clamp(amb->getBoostMeter() / 100.0f, 0.0f, 1.0f);
        const int turboFillW = static_cast<int>(std::round(hudTurboFillRect.size.x * ratio));
        if (turboFillW > 0) {
            sf::IntRect croppedFill(hudTurboFillRect.position, { turboFillW, hudTurboFillRect.size.y });
            sf::Sprite turboFill(shiftHudTexture, croppedFill);
            turboFill.setScale({ hudScale, hudScale });
            turboFill.setPosition({ turboPos.x + 16.0f * hudScale, turboPos.y + 4.0f * hudScale });

            sf::Color turboCol = amb->isLimpMode() ? sf::Color(110, 115, 125)
                : amb->isBoosting() ? sf::Color(255, 185, 55)
                : (ratio >= 0.25f) ? sf::Color(55, 215, 255)
                : sf::Color(40, 130, 165);
            turboFill.setColor(turboCol);
            window.draw(turboFill);
        }
    }

    {
        const sf::Texture& mmTex = world.getMinimapTexture();
        const sf::Vector2u mmSize = mmTex.getSize();
        if (mmSize.x > 0 && mmSize.y > 0) {
            const sf::Vector2f mmPos(16.0f, Constants::WIN_H - static_cast<float>(mmSize.y) - 16.0f);
            sf::RectangleShape mmFrame({ static_cast<float>(mmSize.x), static_cast<float>(mmSize.y) });
            mmFrame.setPosition(mmPos);
            mmFrame.setFillColor(sf::Color(16, 18, 26, 220));
            mmFrame.setOutlineThickness(2.0f);
            mmFrame.setOutlineColor(sf::Color(74, 80, 94));
            window.draw(mmFrame);

            sf::Sprite mmSpr(mmTex);
            mmSpr.setPosition(mmPos);
            mmSpr.setColor(sf::Color(255, 255, 255, 230));
            window.draw(mmSpr);

            const sf::FloatRect wb = world.getBounds();
            auto toMap = [&](sf::Vector2f worldPx) -> sf::Vector2f {
                const float nx = std::clamp((worldPx.x - wb.position.x) / wb.size.x, 0.0f, 1.0f);
                const float ny = std::clamp((worldPx.y - wb.position.y) / wb.size.y, 0.0f, 1.0f);
                return { mmPos.x + nx * mmSize.x, mmPos.y + ny * mmSize.y };
            };

            auto drawDot = [&](sf::Vector2f p, float r, sf::Color col) {
                sf::CircleShape dot(r);
                dot.setOrigin({ r, r });
                dot.setPosition(p);
                dot.setFillColor(col);
                dot.setOutlineThickness(1.0f);
                dot.setOutlineColor(sf::Color(9, 10, 14));
                window.draw(dot);
            };

            drawDot(toMap(world.getHospitalErPosPx()), 4.0f, sf::Color(65, 235, 120));

            if (shiftPhase == ShiftPhase::Active) {
                for (const auto& call : activeCalls) {
                    const bool red = (call.tier == CallTier::CodeRed);
                    const float pulseR = red ? (3.5f + 1.0f * std::abs(std::sin(beaconPulse * 8.0f))) : 3.2f;
                    drawDot(toMap(call.posPx), pulseR, red ? sf::Color(255, 70, 80) : sf::Color(65, 220, 255));
                }
                drawDot(toMap(rivalPosPx), 3.6f, sf::Color(255, 185, 55));
            }

            drawDot(toMap(ambPos), 4.0f, sf::Color(255, 255, 255));
        }
    }

    if (hasUiFont) {
        auto drawLabel = [&](const std::string& str, sf::Vector2f pos, unsigned int size, sf::Color col) {
            sf::Text txt(uiFont, str, size);
            txt.setPosition(pos);
            txt.setFillColor(col);
            txt.setOutlineThickness(2.0f);
            txt.setOutlineColor(sf::Color(12, 14, 20));
            window.draw(txt);
        };

        const std::string phaseLabel = (shiftPhase == ShiftPhase::Finished) ? "SHIFT COMPLETE"
            : (playerState == UnitState::Empty) ? "STANDBY: RESPOND TO CALL"
            : (playerState == UnitState::Loading) ? "LOADING PATIENT..."
            : (playerState == UnitState::Carrying) ? (carriedTier == CallTier::CodeRed ? "CODE RED: TO ER!" : "CARRYING: TO ER")
            : "UNLOADING AT ER...";
        drawLabel(phaseLabel, { 18.0f, 56.0f }, 13, sf::Color(235, 240, 248));
        drawLabel("SCORE: " + std::to_string(score) + "  FLOW: " + std::to_string(flowMultiplier) + "x", { 18.0f, 74.0f }, 12, sf::Color(255, 215, 95));
        drawLabel("TURBO [SHIFT]", { turboPos.x + 2.0f, turboPos.y - 16.0f }, 11, sf::Color(145, 225, 255));

        {
            drawLabel("BAI " + std::to_string(playerDeliveries), { sbPos.x + 34.0f, sbPos.y + 12.0f }, 12, sf::Color(155, 240, 255));
            drawLabel(std::to_string(rivalDeliveries) + " Kamote_Driver69", { sbPos.x + 170.0f, sbPos.y + 12.0f }, 12, sf::Color(255, 215, 90));

            const std::string waveName = (shiftTimeLeft <= 60.0f) ? "CODE RED SURGE"
                : (shiftTimeLeft <= 120.0f) ? "RUSH HOUR"
                : "DISPATCH";
            const sf::Color waveCol = (shiftTimeLeft <= 60.0f) ? sf::Color(255, 95, 95)
                : (shiftTimeLeft <= 120.0f) ? sf::Color(255, 195, 75)
                : sf::Color(125, 220, 255);
            drawLabel(waveName, { Constants::WIN_W * 0.5f - 44.0f, sbPos.y + 43.0f }, 11, waveCol);
        }

        if (statusBannerTimer > 0.0f && !statusBanner.empty()) {
            drawLabel(statusBanner, { Constants::WIN_W * 0.5f - 165.0f, sbPos.y + 60.0f }, 15, sf::Color(255, 235, 120));
        }

        if (shiftPhase == ShiftPhase::Finished) {
            sf::RectangleShape dim({ Constants::WIN_W, Constants::WIN_H });
            dim.setFillColor(sf::Color(10, 12, 22, 165));
            window.draw(dim);

            constexpr float RS = 3.0f;
            const float pw = resultsPanelRect.size.x * RS;
            const float ph = resultsPanelRect.size.y * RS;
            const float px = std::floor(Constants::WIN_W * 0.5f - pw * 0.5f);
            const float py = std::floor(Constants::WIN_H * 0.5f - ph * 0.5f);

            sf::Sprite panelSpr(resultsTexture, resultsPanelRect);
            panelSpr.setScale({ RS, RS });
            panelSpr.setPosition({ px, py });
            window.draw(panelSpr);

            const int bannerIdx = (playerDeliveries > rivalDeliveries) ? 0
                : (playerDeliveries == rivalDeliveries) ? 1
                : 2;
            const sf::IntRect& bRect = resultsBannerRects[bannerIdx];
            sf::Sprite bannerSpr(resultsTexture, bRect);
            bannerSpr.setOrigin({ bRect.size.x * 0.5f, bRect.size.y * 0.5f });
            bannerSpr.setScale({ RS, RS });
            bannerSpr.setPosition({ px + 109.0f * RS, py + 39.0f * RS });
            window.draw(bannerSpr);

            const int rankIdx = (finalRank == 'S') ? 0
                : (finalRank == 'A') ? 1
                : (finalRank == 'B') ? 2
                : 3;
            const sf::IntRect& rRect = resultsRankRects[rankIdx];
            sf::Sprite rankSpr(resultsTexture, rRect);
            rankSpr.setOrigin({ rRect.size.x * 0.5f, rRect.size.y * 0.5f });
            rankSpr.setScale({ RS, RS });
            rankSpr.setPosition({ px + 186.0f * RS, py + 89.0f * RS });
            window.draw(rankSpr);

            drawLabel("DRIVER", { px + 18.0f * RS, py + 56.0f * RS }, 15, sf::Color(255, 208, 77));
            drawLabel("PATIENTS", { px + 92.0f * RS, py + 56.0f * RS }, 15, sf::Color(255, 208, 77));
            drawLabel("SCORE", { px + 130.0f * RS, py + 56.0f * RS }, 15, sf::Color(255, 208, 77));

            drawLabel("BAI (YOU)", { px + 18.0f * RS, py + 75.0f * RS }, 16, sf::Color(124, 224, 255));
            drawLabel(std::to_string(playerDeliveries), { px + 102.0f * RS, py + 75.0f * RS }, 16, sf::Color(238, 242, 250));
            drawLabel(std::to_string(score), { px + 130.0f * RS, py + 75.0f * RS }, 16, sf::Color(255, 243, 168));

            drawLabel("Kamote_Driver69", { px + 18.0f * RS, py + 97.0f * RS }, 14, sf::Color(255, 195, 95));
            drawLabel(std::to_string(rivalDeliveries), { px + 102.0f * RS, py + 97.0f * RS }, 16, sf::Color(238, 242, 250));
            drawLabel(std::to_string(rivalScore), { px + 130.0f * RS, py + 97.0f * RS }, 16, sf::Color(255, 215, 90));

            if (editingHighScoreName) {
                drawLabel("DRIVER: " + playerNameInput + "_   [ENTER TO SAVE]", { px + 18.0f * RS, py + 111.0f * RS }, 13, sf::Color(89, 235, 135));
            } else if (highScoreRecordedForRun && score > 0) {
                drawLabel("SAVED TO HIGH SCORES (" + (playerNameInput.empty() ? std::string("BAI") : playerNameInput) + ")", { px + 18.0f * RS, py + 111.0f * RS }, 13, sf::Color(124, 224, 255));
            }
        }
    }

    if (startCountdownTimer > 0.0f) {
        int idx = 0;
        float beatTime = 0.0f;
        if (startCountdownTimer > 2.7f) {
            idx = 0;
            beatTime = 3.6f - startCountdownTimer;
        } else if (startCountdownTimer > 1.8f) {
            idx = 1;
            beatTime = 2.7f - startCountdownTimer;
        } else if (startCountdownTimer > 0.9f) {
            idx = 2;
            beatTime = 1.8f - startCountdownTimer;
        } else {
            idx = 3;
            beatTime = 0.9f - startCountdownTimer;
        }

        const float pop = std::clamp(beatTime / 0.16f, 0.0f, 1.0f);
        const float sc = 5.6f - 1.6f * pop;
        const std::uint8_t alpha = (idx == 3 && startCountdownTimer < 0.25f)
            ? static_cast<std::uint8_t>(std::clamp(startCountdownTimer / 0.25f, 0.0f, 1.0f) * 255.0f)
            : 255;

        window.setView(uiView);
        sf::Sprite cdSpr(countdownTexture, countdownRects[idx]);
        cdSpr.setOrigin({ countdownRects[idx].size.x * 0.5f, countdownRects[idx].size.y * 0.5f });
        cdSpr.setScale({ sc, sc });
        cdSpr.setPosition({ Constants::WIN_W * 0.5f, Constants::WIN_H * 0.36f });
        cdSpr.setColor(sf::Color(255, 255, 255, alpha));
        window.draw(cdSpr);
    }

    if (transitionState == TransitionState::MenuToGameIn) {
        constexpr float TRANSITION_IN_DUR = 0.45f;
        const float p = std::clamp(transitionTimer / TRANSITION_IN_DUR, 0.0f, 1.0f);
        const std::uint8_t alpha = static_cast<std::uint8_t>((1.0f - p) * 255.0f);
        window.setView(uiView);
        sf::RectangleShape fade({ Constants::WIN_W, Constants::WIN_H });
        fade.setFillColor(sf::Color(14, 16, 30, alpha));
        window.draw(fade);
    }

    window.display();
}

void Game::loadHighScores()
{
    highScores.clear();
    std::ifstream in("highscores.txt");
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        HighScoreEntry e;
        if (std::isdigit(static_cast<unsigned char>(line[0]))) {
            if (iss >> e.score) {
                e.name = "BAI";
                highScores.push_back(e);
            }
        } else {
            if (iss >> e.name >> e.score) {
                if (!(iss >> e.deliveries)) e.deliveries = 0;
                if (!(iss >> e.rank)) e.rank = 'B';
                highScores.push_back(e);
            }
        }
    }
    std::sort(highScores.begin(), highScores.end(), [](const HighScoreEntry& a, const HighScoreEntry& b) {
        return a.score > b.score;
    });
    if (highScores.size() > 5)
        highScores.resize(5);
}

void Game::saveHighScore(const std::string& name, int newScore, int deliveries, char rank)
{
    if (newScore <= 0)
        return;
    loadHighScores();
    HighScoreEntry entry;
    entry.name = name.empty() ? "BAI" : name;
    entry.score = newScore;
    entry.deliveries = deliveries;
    entry.rank = rank;
    highScores.push_back(entry);
    std::sort(highScores.begin(), highScores.end(), [](const HighScoreEntry& a, const HighScoreEntry& b) {
        return a.score > b.score;
    });
    if (highScores.size() > 5)
        highScores.resize(5);
    std::ofstream out("highscores.txt", std::ios::trunc);
    for (const auto& e : highScores)
        out << e.name << ' ' << e.score << ' ' << e.deliveries << ' ' << e.rank << '\n';
}

void Game::spawnPopup(const std::string& text, sf::Vector2f posPx, sf::Color col, unsigned int size)
{
    WorldPopup p;
    p.text = text;
    p.posPx = posPx;
    p.life = 1.05f;
    p.maxLife = 1.05f;
    p.color = col;
    p.size = size;
    worldPopups.push_back(std::move(p));
}

void Game::activateMenuSelection()
{
    if (menuSelectedIndex == 0) {
        if (transitionState == TransitionState::None) {
            transitionState = TransitionState::MenuToGameOut;
            transitionTimer = 0.0f;
        }
    } else {
        loadHighScores();
        showingHighScores = true;
    }
}

void Game::applyViewport()
{
    const sf::Vector2u ws = window.getSize();
    if (ws.x == 0 || ws.y == 0)
        return;

    const float winRatio = static_cast<float>(ws.x) / static_cast<float>(ws.y);
    const float targetRatio = Constants::WIN_W / Constants::WIN_H;
    sf::FloatRect vp({ 0.0f, 0.0f }, { 1.0f, 1.0f });
    if (winRatio > targetRatio) {
        const float w = targetRatio / winRatio;
        vp.position.x = (1.0f - w) * 0.5f;
        vp.size.x = w;
    } else if (winRatio < targetRatio) {
        const float h = winRatio / targetRatio;
        vp.position.y = (1.0f - h) * 0.5f;
        vp.size.y = h;
    }
    view.setViewport(vp);
    uiView.setViewport(vp);
}

void Game::toggleBorderlessFullscreen()
{
    isBorderlessFullscreen = !isBorderlessFullscreen;
    if (isBorderlessFullscreen) {
        window.create(
            sf::VideoMode::getDesktopMode(),
            "Ambulansya ni Bai",
            sf::Style::None
        );
    } else {
        window.create(
            sf::VideoMode({ static_cast<unsigned int>(Constants::WIN_W), static_cast<unsigned int>(Constants::WIN_H) }),
            "Ambulansya ni Bai",
            sf::Style::Titlebar | sf::Style::Close
        );
    }
    window.setVerticalSyncEnabled(true);
    applyViewport();
}

void Game::renderMainMenu()
{
    constexpr float S = 4.0f;
    constexpr float TRANSITION_OUT_DUR = 0.65f;
    const bool transitioning = (transitionState == TransitionState::MenuToGameOut);
    const float tp = transitioning ? std::clamp(transitionTimer / TRANSITION_OUT_DUR, 0.0f, 1.0f) : 0.0f;

    window.clear(sf::Color(14, 16, 30));
    window.setView(uiView);

    sf::Sprite bgSpr(menuBgTexture);
    bgSpr.setScale({ S, S });
    bgSpr.setPosition({ 0.0f, 0.0f });
    window.draw(bgSpr);

    sf::RectangleShape cursorMask({ 14.0f * S, 14.0f * S });
    cursorMask.setPosition({ 6.0f * S, 88.0f * S });
    cursorMask.setFillColor(sf::Color(24, 26, 51));
    window.draw(cursorMask);

    const float flashRate = transitioning ? 10.0f : 4.0f;
    const int frameIdx = static_cast<int>(menuAnimTimer * flashRate) % 2;
    sf::RectangleShape ambRoadMask({ 46.0f * S, 82.0f * S });
    ambRoadMask.setPosition({ 246.0f * S, 68.0f * S });
    ambRoadMask.setFillColor(sf::Color(32, 34, 54));
    window.draw(ambRoadMask);

    const float ambY = 68.0f * S - (tp * tp) * 520.0f;
    sf::Sprite ambSpr(menuAmbTexture, sf::IntRect({ frameIdx * 46, 0 }, { 46, 82 }));
    ambSpr.setScale({ S, S });
    ambSpr.setPosition({ 246.0f * S, ambY });
    window.draw(ambSpr);

    const float selY = (menuSelectedIndex == 0) ? (86.0f * S) : (108.0f * S);
    sf::RectangleShape selOutline({ 98.0f * S, 19.0f * S });
    selOutline.setPosition({ 28.0f * S, selY });
    selOutline.setFillColor(sf::Color::Transparent);
    selOutline.setOutlineThickness(3.0f);
    selOutline.setOutlineColor(sf::Color(255, 208, 77));
    window.draw(selOutline);

    sf::Sprite cursorSpr(menuUiTexture, menuSirenCursorRects[frameIdx]);
    cursorSpr.setScale({ S, S });
    cursorSpr.setPosition({ 6.0f * S, (menuSelectedIndex == 0 ? 88.0f : 110.0f) * S });
    window.draw(cursorSpr);

    if (showingHighScores) {
        sf::RectangleShape dim({ Constants::WIN_W, Constants::WIN_H });
        dim.setFillColor(sf::Color(12, 14, 24, 190));
        window.draw(dim);

        constexpr float HS = 3.0f;
        const sf::Vector2u hsSize = highScoresTexture.getSize();
        const float px = std::floor(Constants::WIN_W * 0.5f - (hsSize.x * HS) * 0.5f);
        const float py = std::floor(Constants::WIN_H * 0.5f - (hsSize.y * HS) * 0.5f);

        sf::Sprite hsSpr(highScoresTexture);
        hsSpr.setScale({ HS, HS });
        hsSpr.setPosition({ px, py });
        window.draw(hsSpr);

        if (hasUiFont) {
            auto drawMenuText = [&](const std::string& str, sf::Vector2f pos, unsigned int size, sf::Color col) {
                sf::Text txt(uiFont, str, size);
                txt.setFillColor(col);
                txt.setPosition(pos);
                window.draw(txt);
            };

            drawMenuText("#", { px + 18.0f * HS, py + 32.0f * HS }, 14, sf::Color(255, 208, 77));
            drawMenuText("DRIVER", { px + 36.0f * HS, py + 32.0f * HS }, 14, sf::Color(255, 208, 77));
            drawMenuText("SCORE", { px + 106.0f * HS, py + 32.0f * HS }, 14, sf::Color(255, 208, 77));
            drawMenuText("DELIV", { px + 150.0f * HS, py + 32.0f * HS }, 14, sf::Color(255, 208, 77));
            drawMenuText("RANK", { px + 182.0f * HS, py + 32.0f * HS }, 14, sf::Color(255, 208, 77));

            if (highScores.empty()) {
                drawMenuText("NO SHIFTS RECORDED YET!", { px + 46.0f * HS, py + 72.0f * HS }, 18, sf::Color(207, 214, 230));
            } else {
                static constexpr float rowY[5] = { 46.5f, 62.5f, 77.5f, 92.5f, 107.5f };
                for (std::size_t i = 0; i < highScores.size(); ++i) {
                    const auto& e = highScores[i];
                    const sf::Color col = (i == 0) ? sf::Color(255, 243, 168) : sf::Color(238, 242, 250);
                    const float ry = py + rowY[i] * HS;
                    drawMenuText("#" + std::to_string(i + 1), { px + 18.0f * HS, ry }, 15, col);
                    drawMenuText(e.name, { px + 36.0f * HS, ry }, 15, col);
                    drawMenuText(std::to_string(e.score), { px + 106.0f * HS, ry }, 15, col);
                    drawMenuText(std::to_string(e.deliveries), { px + 158.0f * HS, ry }, 15, col);
                    drawMenuText(std::string(1, e.rank), { px + 188.0f * HS, ry }, 15, col);
                }
            }
        }
    }

    if (transitioning) {
        const float fadeP = std::clamp((tp - 0.25f) / 0.75f, 0.0f, 1.0f);
        const std::uint8_t alpha = static_cast<std::uint8_t>(fadeP * 255.0f);
        sf::RectangleShape fade({ Constants::WIN_W, Constants::WIN_H });
        fade.setFillColor(sf::Color(14, 16, 30, alpha));
        window.draw(fade);
    }
}
