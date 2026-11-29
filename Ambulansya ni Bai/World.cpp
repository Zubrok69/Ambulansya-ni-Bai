#include "World.h"
#include "Constants.h"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <string>

namespace {
    constexpr float TILE_SIZE = 96.0f;

    bool isStreetId(int id)
    {
        return id == 1 || id == 2 || id == 3 || id == 4;
    }

    bool isRoadId(int id)
    {
        return isStreetId(id) || id == 7;
    }
}

sf::IntRect World::getUrbanFrame(const std::string& name) const
{
    auto it = urbanFrames.find(name);
    if (it != urbanFrames.end())
        return it->second;
    return sf::IntRect({ 0, 0 }, { 32, 32 });
}

sf::IntRect World::getExtraFrame(const std::string& name) const
{
    auto it = extraFrames.find(name);
    if (it != extraFrames.end())
        return it->second;
    return sf::IntRect({ 0, 0 }, { 32, 32 });
}

sf::IntRect World::getPropsPlusFrame(const std::string& name) const
{
    auto it = propsPlusFrames.find(name);
    if (it != propsPlusFrames.end())
        return it->second;
    return sf::IntRect({ 0, 0 }, { 16, 16 });
}

sf::IntRect World::getParkFrame(const std::string& name) const
{
    auto it = parkFrames.find(name);
    if (it != parkFrames.end())
        return it->second;
    return sf::IntRect({ 0, 0 }, { 32, 32 });
}

sf::IntRect World::getVendorFrame(const std::string& name) const
{
    auto it = vendorsFrames.find(name);
    if (it != vendorsFrames.end())
        return it->second;
    return sf::IntRect({ 0, 0 }, { 16, 24 });
}

void World::appendQuad(sf::VertexArray& va, sf::FloatRect dest, sf::IntRect src, bool rotate90) const
{
    const float x0 = std::floor(dest.position.x);
    const float y0 = std::floor(dest.position.y);
    const float x1 = std::floor(dest.position.x + dest.size.x);
    const float y1 = std::floor(dest.position.y + dest.size.y);

    const float u0 = static_cast<float>(src.position.x);
    const float v0 = static_cast<float>(src.position.y);
    const float u1 = u0 + static_cast<float>(src.size.x);
    const float v1 = v0 + static_cast<float>(src.size.y);

    sf::Vector2f t00(u0, v0), t10(u1, v0), t11(u1, v1), t01(u0, v1);
    if (rotate90) {
        t00 = { u0, v1 };
        t10 = { u0, v0 };
        t11 = { u1, v0 };
        t01 = { u1, v1 };
    }

    va.append(sf::Vertex({ x0, y0 }, sf::Color::White, t00));
    va.append(sf::Vertex({ x1, y0 }, sf::Color::White, t10));
    va.append(sf::Vertex({ x1, y1 }, sf::Color::White, t11));

    va.append(sf::Vertex({ x0, y0 }, sf::Color::White, t00));
    va.append(sf::Vertex({ x1, y1 }, sf::Color::White, t11));
    va.append(sf::Vertex({ x0, y1 }, sf::Color::White, t01));
}

static void appendShadowQuad(sf::VertexArray& va, sf::FloatRect dest, std::uint8_t alpha = 70)
{
    const float x0 = std::floor(dest.position.x);
    const float y0 = std::floor(dest.position.y);
    const float x1 = std::floor(dest.position.x + dest.size.x);
    const float y1 = std::floor(dest.position.y + dest.size.y);
    const sf::Color col(10, 12, 18, alpha);
    const sf::Vector2f uv(0.0f, 0.0f);

    va.append(sf::Vertex({ x0, y0 }, col, uv));
    va.append(sf::Vertex({ x1, y0 }, col, uv));
    va.append(sf::Vertex({ x1, y1 }, col, uv));
    va.append(sf::Vertex({ x0, y0 }, col, uv));
    va.append(sf::Vertex({ x1, y1 }, col, uv));
    va.append(sf::Vertex({ x0, y1 }, col, uv));
}

bool World::init()
{
    colliders.clear();
    buildings.clear();
    urbanFrames.clear();
    extraFrames.clear();
    propsPlusFrames.clear();
    parkFrames.clear();
    vendorsFrames.clear();
    groundVA.clear();
    parkVA.clear();
    shadowVA.clear();
    structuresVA.clear();
    propsPlusVA.clear();
    vendorsVA.clear();
    extrasVA.clear();
    overlayVA.clear();

    if (!urbanTexture.loadFromFile("Assets/Map/urban_out_v2/urban_tileset_32x32.png"))
        return false;
    urbanTexture.setSmooth(false);

    if (!extraTexture.loadFromFile("Assets/Map/pxl_out/city_tileset.png"))
        return false;
    extraTexture.setSmooth(false);

    if (!propsPlusTexture.loadFromFile("Assets/Map/out/city_props_plus.png"))
        return false;
    propsPlusTexture.setSmooth(false);

    if (!parkTexture.loadFromFile("Assets/Map/out/park_tileset.png"))
        return false;
    parkTexture.setSmooth(false);

    if (!vendorsTexture.loadFromFile("Assets/Map/out/street_vendors.png"))
        return false;
    vendorsTexture.setSmooth(false);

    {
        std::ifstream f("Assets/Map/urban_out_v2/urban_tileset_32x32.json");
        if (!f) return false;
        nlohmann::json sheetJson = nlohmann::json::parse(f);
        for (auto& [name, entry] : sheetJson["frames"].items()) {
            const auto& fr = entry["frame"];
            urbanFrames[name] = sf::IntRect(
                { fr["x"].get<int>(), fr["y"].get<int>() },
                { fr["w"].get<int>(), fr["h"].get<int>() }
            );
        }
    }

    {
        std::ifstream f("Assets/Map/pxl_out/city_tileset.json");
        if (!f) return false;
        nlohmann::json sheetJson = nlohmann::json::parse(f);
        for (auto& [name, entry] : sheetJson["frames"].items()) {
            const auto& fr = entry["frame"];
            extraFrames[name] = sf::IntRect(
                { fr["x"].get<int>(), fr["y"].get<int>() },
                { fr["w"].get<int>(), fr["h"].get<int>() }
            );
        }
    }

    {
        std::ifstream f("Assets/Map/out/city_props_plus.json");
        if (!f) return false;
        nlohmann::json ppJson = nlohmann::json::parse(f);
        for (auto& [name, entry] : ppJson["frames"].items()) {
            const auto& fr = entry["frame"];
            propsPlusFrames[name] = sf::IntRect(
                { fr["x"].get<int>(), fr["y"].get<int>() },
                { fr["w"].get<int>(), fr["h"].get<int>() }
            );
        }
    }

    {
        std::ifstream f("Assets/Map/out/park_tileset.json");
        if (!f) return false;
        nlohmann::json pkJson = nlohmann::json::parse(f);
        for (auto& [name, entry] : pkJson["frames"].items()) {
            const auto& fr = entry["frame"];
            parkFrames[name] = sf::IntRect(
                { fr["x"].get<int>(), fr["y"].get<int>() },
                { fr["w"].get<int>(), fr["h"].get<int>() }
            );
        }
    }

    {
        std::ifstream f("Assets/Map/out/street_vendors.json");
        if (!f) return false;
        nlohmann::json vj = nlohmann::json::parse(f);
        for (auto& [name, entry] : vj["frames"].items()) {
            const auto& fr = entry["frame"];
            vendorsFrames[name] = sf::IntRect(
                { fr["x"].get<int>(), fr["y"].get<int>() },
                { fr["w"].get<int>(), fr["h"].get<int>() }
            );
        }
    }

    std::ifstream mapFile("city_map_60x45_sky.json");
    if (!mapFile) return false;
    nlohmann::json mapJson = nlohmann::json::parse(mapFile);

    const int mapW = mapJson["width"].get<int>();
    const int mapH = mapJson["height"].get<int>();
    worldBounds = sf::FloatRect({ 0.0f, 0.0f }, { mapW * TILE_SIZE, mapH * TILE_SIZE });

    ambStartMeters = sf::Vector2f(17.0f * TILE_SIZE, 23.5f * TILE_SIZE) / Constants::PIXELS_PER_METER;

    const auto& ground = mapJson["ground_layer"];
    auto tileAt = [&](int x, int y) -> int {
        if (x < 0 || y < 0 || x >= mapW || y >= mapH) return 0;
        return ground[y][x].get<int>();
    };

    int pondX = -1, pondY = -1;
    for (int y = 2; y < mapH - 3 && pondX < 0; ++y) {
        for (int x = 2; x < mapW - 3 && pondX < 0; ++x) {
            if (tileAt(x, y) == 6 && tileAt(x + 1, y) == 6 &&
                tileAt(x, y + 1) == 6 && tileAt(x + 1, y + 1) == 6) {
                pondX = x;
                pondY = y;
            }
        }
    }

    for (int y = 0; y < mapH; ++y) {
        for (int x = 0; x < mapW; ++x) {
            const int id = tileAt(x, y);
            const sf::FloatRect dest({ x * TILE_SIZE, y * TILE_SIZE }, { TILE_SIZE, TILE_SIZE });

            if (id == 6) {
                std::string pkName = "park_grass_1";
                if (x == pondX && y == pondY) {
                    pkName = "park_pond_tl";
                    colliders.push_back(sf::FloatRect({ pondX * TILE_SIZE + 14.0f, pondY * TILE_SIZE + 14.0f }, { TILE_SIZE * 2.0f - 28.0f, TILE_SIZE * 2.0f - 28.0f }));
                } else if (x == pondX + 1 && y == pondY) {
                    pkName = "park_pond_tr";
                } else if (x == pondX && y == pondY + 1) {
                    pkName = "park_pond_bl";
                } else if (x == pondX + 1 && y == pondY + 1) {
                    pkName = "park_pond_br";
                } else {
                    const int r = (x * 17 + y * 31) % 10;
                    if (r == 0) pkName = "park_flowerbed";
                    else if (r < 4) pkName = "park_grass_flowers";
                    else if (r < 7) pkName = "park_grass_2";
                }
                appendQuad(parkVA, dest, getParkFrame(pkName));
                continue;
            }
            if (id == 8) {
                std::string pzName = "park_plaza_center";
                if (tileAt(x, y - 1) != 8) pzName = "park_plaza_edge_t";
                else if (tileAt(x, y + 1) != 8) pzName = "park_plaza_edge_b";
                else if (tileAt(x - 1, y) != 8) pzName = "park_plaza_edge_l";
                else if (tileAt(x + 1, y) != 8) pzName = "park_plaza_edge_r";
                appendQuad(parkVA, dest, getParkFrame(pzName));
                continue;
            }

            std::string tileName = "sidewalk_plain";
            switch (id) {
                case 0: {
                    const bool rTop = isRoadId(tileAt(x, y - 1));
                    const bool rBot = isRoadId(tileAt(x, y + 1));
                    const bool rLeft = isRoadId(tileAt(x - 1, y));
                    const bool rRight = isRoadId(tileAt(x + 1, y));

                    if (rBot && rRight) tileName = "sidewalk_outer_br";
                    else if (rBot && rLeft) tileName = "sidewalk_outer_bl";
                    else if (rBot) tileName = "sidewalk_curb_b";
                    else if (rTop) tileName = "sidewalk_curb_t";
                    else if (rRight) tileName = "sidewalk_curb_r";
                    else if (rLeft) tileName = "sidewalk_curb_l";
                    else tileName = "sidewalk_plain";
                    break;
                }
                case 1:
                    tileName = "road_h";
                    break;
                case 2:
                    tileName = "road_v";
                    break;
                case 3:
                    tileName = "road_cross";
                    break;
                case 4: {
                    const bool horizAdj = (tileAt(x - 1, y) == 3) || (tileAt(x + 1, y) == 3);
                    tileName = horizAdj ? "road_crosswalk_h" : "road_crosswalk_v";
                    break;
                }
                case 5:
                    tileName = "rail_track_h";
                    break;
                case 6:
                    tileName = "grass_plain";
                    break;
                case 7: {
                    const bool pTop = (tileAt(x, y - 1) == 7);
                    const bool pBot = (tileAt(x, y + 1) == 7);
                    const bool pLeft = (tileAt(x - 1, y) == 7);
                    const bool adjStreet =
                        isStreetId(tileAt(x, y - 1)) || isStreetId(tileAt(x, y + 1)) ||
                        isStreetId(tileAt(x - 1, y)) || isStreetId(tileAt(x + 1, y));
                    const bool drivewayNeck =
                        (tileAt(x, y + 1) == 7 && isStreetId(tileAt(x, y + 2))) ||
                        (tileAt(x, y - 1) == 7 && isStreetId(tileAt(x, y - 2))) ||
                        (tileAt(x + 1, y) == 7 && isStreetId(tileAt(x + 2, y))) ||
                        (tileAt(x - 1, y) == 7 && isStreetId(tileAt(x - 2, y)));

                    const bool pRight = (tileAt(x + 1, y) == 7);
                    if (!adjStreet && !drivewayNeck && ((!pBot && pTop) || (!pTop && pBot)))
                        tileName = "parking_stall_v";
                    else if (!adjStreet && !drivewayNeck && ((!pLeft && pTop) || (!pRight && pTop)))
                        tileName = "parking_stall_h";
                    else
                        tileName = "parking_asphalt";
                    break;
                }
                case 8:
                    tileName = "park_plaza";
                    break;
                default:
                    break;
            }

            appendQuad(groundVA, dest, getUrbanFrame(tileName));

            if (id == 3 && x > 0 && y > 0 && tileAt(x - 1, y - 1) == 0) {
                const float lx = (x - 1) * TILE_SIZE;
                const float ly = (y - 1) * TILE_SIZE;
                appendQuad(
                    structuresVA,
                    sf::FloatRect({ lx, ly }, { TILE_SIZE, TILE_SIZE }),
                    getUrbanFrame("prop_traffic_light")
                );
                colliders.push_back(sf::FloatRect({ lx + TILE_SIZE * 0.35f, ly + TILE_SIZE * 0.45f }, { TILE_SIZE * 0.3f, TILE_SIZE * 0.4f }));
            }
        }
    }

    std::vector<bool> occupiedTile(static_cast<std::size_t>(mapW * mapH), false);
    std::vector<bool> buildingBaseTile(static_cast<std::size_t>(mapW * mapH), false);
    auto markOccupied = [&](int tx, int ty) {
        if (tx >= 0 && ty >= 0 && tx < mapW && ty < mapH)
            occupiedTile[static_cast<std::size_t>(ty * mapW + tx)] = true;
    };
    auto isOccupied = [&](int tx, int ty) -> bool {
        if (tx < 0 || ty < 0 || tx >= mapW || ty >= mapH) return true;
        return occupiedTile[static_cast<std::size_t>(ty * mapW + tx)];
    };

    if (pondX >= 0 && pondY >= 0) {
        markOccupied(pondX, pondY);
        markOccupied(pondX + 1, pondY);
        markOccupied(pondX, pondY + 1);
        markOccupied(pondX + 1, pondY + 1);
    }
    for (int y = 1; y < mapH; ++y) {
        for (int x = 1; x < mapW; ++x) {
            if (tileAt(x, y) == 3 && tileAt(x - 1, y - 1) == 0)
                markOccupied(x - 1, y - 1);
        }
    }

    int bIdx = 0;
    for (const auto& b : mapJson["buildings"]) {
        const int bx = b["x"].get<int>();
        const int by = b["y"].get<int>();
        const int bw = b["w"].get<int>();
        const int floors = b["floors"].get<int>();
        const std::string style = b["style"].get<std::string>();
        const std::string roof = b["roof"].get<std::string>();

        const float bLeft = bx * TILE_SIZE;
        const float bWidth = bw * TILE_SIZE;
        const float roofY = (by - floors) * TILE_SIZE;
        const float bHeight = (floors + 1) * TILE_SIZE;

        appendShadowQuad(shadowVA, sf::FloatRect({ bLeft + 14.0f, roofY + 14.0f }, { bWidth, bHeight }));

        std::string midWall = "wall_concrete_mid";
        std::string midWallAlt = "";
        std::string groundWall = "wall_concrete_lobby";
        std::string groundFlank = "wall_concrete_mid";

        if (style == "glass_tower") {
            midWall = "wall_glass_mid";
            groundWall = "wall_glass_shop";
            groundFlank = "wall_glass_mid";
        } else if (style == "dark_office") {
            midWall = "wall_dark_mid";
            groundWall = "wall_dark_shop";
            groundFlank = "wall_dark_mid";
        } else if (style == "apartment_shop") {
            midWall = "wall_brick_mid";
            groundWall = "wall_brick_shop";
            groundFlank = "wall_brick_shop";
        } else if (style == "sand_shop") {
            midWall = "wall_sand_mid";
            groundWall = "wall_sand_shop";
            groundFlank = "wall_sand_shop";
        } else if (style == "cafe_shop") {
            midWall = "wall_cafe_mid";
            groundWall = "wall_cafe_shop";
            groundFlank = "wall_cafe_mid";
        } else if (style == "bodega_shop") {
            midWall = "wall_bodega_mid";
            groundWall = "wall_bodega_shop";
            groundFlank = "wall_bodega_shop";
        } else if (style == "sky_steel") {
            midWall = "wall_sky_steel_mid";
            midWallAlt = "wall_sky_steel_mid2";
            groundWall = "wall_sky_steel_lobby";
            groundFlank = "wall_sky_steel_mid";
        } else if (style == "sky_amber") {
            midWall = "wall_sky_amber_mid";
            midWallAlt = "wall_sky_amber_mid2";
            groundWall = "wall_sky_amber_lobby";
            groundFlank = "wall_sky_amber_mid";
        } else if (style == "sky_teal") {
            midWall = "wall_sky_teal_mid";
            midWallAlt = "wall_sky_teal_mid2";
            groundWall = "wall_sky_teal_lobby";
            groundFlank = "wall_sky_teal_mid";
        } else if (style == "sky_terra") {
            midWall = "wall_sky_terra_mid";
            midWallAlt = "wall_sky_terra_mid2";
            groundWall = "wall_sky_terra_lobby";
            groundFlank = "wall_sky_terra_mid";
        } else if (style == "sky_silver") {
            midWall = "wall_sky_silver_mid";
            midWallAlt = "wall_sky_silver_mid2";
            groundWall = "wall_sky_silver_lobby";
            groundFlank = "wall_sky_silver_mid";
        } else if (style == "sky_espresso") {
            midWall = "wall_sky_espresso_mid";
            midWallAlt = "wall_sky_espresso_mid2";
            groundWall = "wall_sky_espresso_lobby";
            groundFlank = "wall_sky_espresso_mid";
        } else if (style == "sky_gold") {
            midWall = "wall_sky_gold_mid";
            midWallAlt = "wall_sky_gold_mid2";
            groundWall = "wall_sky_gold_lobby";
            groundFlank = "wall_sky_gold_mid";
        } else if (style == "sky_slate") {
            midWall = "wall_sky_slate_mid";
            midWallAlt = "wall_sky_slate_mid2";
            groundWall = "wall_sky_slate_lobby";
            groundFlank = "wall_sky_slate_mid";
        } else if (bIdx == 1) {

            midWall = "wall_hospital_mid";
            groundWall = "wall_hospital_er";
            groundFlank = "wall_hospital_mid";
            hospitalErPosPx = { (bx + bw * 0.5f) * TILE_SIZE, (by + 2.5f) * TILE_SIZE };
        }

        const sf::IntRect midRect = getUrbanFrame(midWall);
        const sf::IntRect midAltRect = midWallAlt.empty() ? midRect : getUrbanFrame(midWallAlt);
        const sf::IntRect entranceRect = getUrbanFrame(groundWall);
        const sf::IntRect flankRect = getUrbanFrame(groundFlank);
        const int entranceCol = bw / 2;

        BuildingVisual bv;
        bv.visualBounds = sf::FloatRect({ bLeft, roofY }, { bWidth, bHeight });
        bv.sortY = (by + 1) * TILE_SIZE;
        bv.alpha = 255.0f;

        for (int dx = 0; dx < bw; ++dx) {
            const float cx = (bx + dx) * TILE_SIZE;
            appendQuad(bv.va, sf::FloatRect({ cx, by * TILE_SIZE }, { TILE_SIZE, TILE_SIZE }), (dx == entranceCol) ? entranceRect : flankRect);
            for (int f = 1; f < floors; ++f) {
                const sf::IntRect& wallRect = (((f + dx) % 2) == 0) ? midRect : midAltRect;
                appendQuad(bv.va, sf::FloatRect({ cx, (by - f) * TILE_SIZE }, { TILE_SIZE, TILE_SIZE }), wallRect);
            }
        }

        for (int dx = 0; dx < bw; ++dx) {
            const float cx = (bx + dx) * TILE_SIZE;
            std::string rName = "roof_flat";
            if (roof == "helipad") {
                rName = (dx == bw / 2) ? "roof_helipad" : "roof_flat";
            } else if (roof == "rooftop_ac_garden") {
                rName = (dx == 0) ? "roof_flat_ac" : ((dx == bw - 1) ? "roof_solar" : "roof_flat");
            } else if (roof == "sloped_shingle") {
                rName = (bIdx % 2 == 0) ? "roof_shingle_red" : "roof_shingle_blue";
            } else if (roof == "terracotta_ac") {
                rName = "roof_terracotta_ac";
            } else if (roof == "brown_crate") {
                rName = "roof_brown_crate";
            } else if (roof == "slate_crate") {
                rName = "roof_slate_crate";
            } else if (roof == "sky_spire") {
                rName = (bw <= 2 || dx == bw / 2) ? "roof_sky_spire" : "roof_sky_parapet";
            } else if (roof == "sky_crown") {
                rName = (bw <= 2 || dx == bw / 2) ? "roof_sky_crown" : "roof_sky_parapet";
            } else if (roof == "sky_arch") {
                rName = (bw <= 2 || dx == bw / 2) ? "roof_sky_arch" : "roof_sky_parapet";
            } else if (roof == "sky_parapet") {
                rName = "roof_sky_parapet";
            } else if (roof == "flat_roof" && dx == 0) {
                rName = "roof_flat_ac";
            }
            appendQuad(bv.va, sf::FloatRect({ cx, roofY }, { TILE_SIZE, TILE_SIZE }), getUrbanFrame(rName));
        }

        if (bIdx == 1) {
            const sf::IntRect crossRect = getPropsPlusFrame("roof_er_cross");
            const float cw = 60.0f;
            const float ch = 60.0f;
            const float cx = bLeft + (bWidth - cw) * 0.5f;
            const float cy = roofY + (TILE_SIZE - ch) * 0.5f;
            appendQuad(bv.rooftopVA, sf::FloatRect({ cx, cy }, { cw, ch }), crossRect);
        } else if (floors >= 2 && roof != "sloped_shingle") {
            const bool isShop = (style == "cafe_shop" || style == "bodega_shop" || style == "sand_shop" || style == "apartment_shop");
            for (int dx = 0; dx < bw; ++dx) {
                const int roll = (bIdx * 17 + dx * 31) % 6;
                std::string rpName;
                if (isShop && dx == bw / 2 && roll < 3) {
                    rpName = "roof_neon_sign";
                } else if (roll == 0) {
                    rpName = "roof_ac_unit";
                } else if (roll == 1 && bw >= 2) {
                    rpName = "roof_water_tank";
                } else if (roll == 2 && floors >= 3) {
                    rpName = "roof_antenna";
                }
                if (!rpName.empty()) {
                    const sf::IntRect r = getPropsPlusFrame(rpName);
                    const float rw = r.size.x * 2.2f;
                    const float rh = r.size.y * 2.2f;
                    const float rx = (bx + dx) * TILE_SIZE + (TILE_SIZE - rw) * 0.5f;
                    const float ry = roofY + (TILE_SIZE - rh) * 0.5f;
                    appendQuad(bv.rooftopVA, sf::FloatRect({ rx, ry }, { rw, rh }), r);
                }
            }
        }

        for (int dx = 0; dx < bw; ++dx) {
            markOccupied(bx + dx, by);
            if (bx + dx >= 0 && bx + dx < mapW && by >= 0 && by < mapH)
                buildingBaseTile[static_cast<std::size_t>(by * mapW + (bx + dx))] = true;
        }

        buildings.push_back(std::move(bv));
        colliders.push_back(sf::FloatRect({ bLeft, by * TILE_SIZE }, { bWidth, TILE_SIZE }));
        ++bIdx;
    }

    const std::array<std::string, 4> treeNames = { "tree_oak", "tree_pine", "tree_palm", "tree_round_park" };
    const std::array<std::string, 3> bushNames = { "bush_round", "bush_wide", "bush_fern" };
    const std::array<std::string, 4> carNames = { "prop_car_purple", "prop_car_blue", "prop_car_stripe", "prop_truck" };
    int treeIdx = 0;
    int bushIdx = 0;
    int potIdx = 0;
    int carIdx = 0;

    for (const auto& p : mapJson["props"]) {
        const std::string type = p["type"].get<std::string>();
        const int ptx = p["x"].get<int>();
        const int pty = p["y"].get<int>();
        const float px = ptx * TILE_SIZE;
        const float py = pty * TILE_SIZE;

        if (type == "pedestrian_overpass") {
            const sf::IntRect r = getUrbanFrame("overpass_bridge_v");
            appendQuad(overlayVA, sf::FloatRect({ px, py }, { TILE_SIZE, TILE_SIZE * 4.0f }), r);
            continue;
        }

        const int groundId = tileAt(ptx, pty);
        const bool blockedGround = (type == "parked_car") ? isStreetId(groundId) : isRoadId(groundId);
        if (blockedGround || groundId == 5 || isOccupied(ptx, pty))
            continue;
        markOccupied(ptx, pty);

        auto propHash = [&](int a, int b) -> unsigned int {
            unsigned int h = static_cast<unsigned int>(a * 73856093 ^ b * 19349663 ^ ptx * 83492791 ^ pty * 2971215073u);
            h ^= h >> 13;
            h *= 0x5bd1e995u;
            h ^= h >> 15;
            return h;
        };

        if (type == "street_tree") {
            const unsigned int h = propHash(treeIdx, 11);
            float jx = (static_cast<float>(h % 19) - 9.0f);
            float jy = (static_cast<float>((h >> 8) % 19) - 9.0f);

            if (isRoadId(tileAt(ptx - 1, pty))) jx = std::max(4.0f, jx);
            if (isRoadId(tileAt(ptx + 1, pty))) jx = std::min(-4.0f, jx);
            if (isRoadId(tileAt(ptx, pty - 1))) jy = std::max(4.0f, jy);
            if (isRoadId(tileAt(ptx, pty + 1))) jy = std::min(-4.0f, jy);
            const bool nearRoad = isRoadId(tileAt(ptx - 1, pty)) || isRoadId(tileAt(ptx + 1, pty))
                || isRoadId(tileAt(ptx, pty - 1)) || isRoadId(tileAt(ptx, pty + 1));
            const float s = nearRoad
                ? TILE_SIZE * 0.84f
                : TILE_SIZE * (0.86f + static_cast<float>((h >> 16) % 18) * 0.01f);
            const float ox = px + (TILE_SIZE - s) * 0.5f + jx;
            const float oy = py + (TILE_SIZE - s) * 0.5f + jy;
            appendQuad(structuresVA, sf::FloatRect({ ox, oy }, { s, s }), getUrbanFrame(treeNames[treeIdx++ % treeNames.size()]));
            colliders.push_back(sf::FloatRect({ ox + s * 0.35f, oy + s * 0.55f }, { s * 0.3f, s * 0.3f }));
        } else if (type == "bush") {
            const unsigned int h = propHash(bushIdx, 29);
            const float jx = (static_cast<float>(h % 37) - 18.0f);
            const float jy = (static_cast<float>((h >> 8) % 37) - 18.0f);
            const float s = TILE_SIZE * (0.44f + static_cast<float>((h >> 16) % 18) * 0.01f);
            const float ox = px + (TILE_SIZE - s) * 0.5f + jx;
            const float oy = py + (TILE_SIZE - s) * 0.5f + jy;
            appendQuad(structuresVA, sf::FloatRect({ ox, oy }, { s, s }), getUrbanFrame(bushNames[bushIdx++ % bushNames.size()]));
        } else if (type == "bush_pot") {
            if (potIdx % 2 == 0) {
                const sf::IntRect r = getPropsPlusFrame("prop_flower_planter");
                const float w = r.size.x * 2.1f;
                const float h = r.size.y * 2.1f;
                const float ox = px + (TILE_SIZE - w) * 0.5f;
                const float oy = py + (TILE_SIZE - h) * 0.5f;
                appendQuad(propsPlusVA, sf::FloatRect({ ox, oy }, { w, h }), r);
                colliders.push_back(sf::FloatRect({ ox + 4.0f, oy + h * 0.35f }, { w - 8.0f, h * 0.6f }));
            } else {
                constexpr float s = TILE_SIZE * 0.58f;
                const float ox = px + (TILE_SIZE - s) * 0.5f;
                const float oy = py + (TILE_SIZE - s) * 0.5f;
                appendQuad(structuresVA, sf::FloatRect({ ox, oy }, { s, s }), getUrbanFrame("bush_planter"));
                colliders.push_back(sf::FloatRect({ ox + s * 0.15f, oy + s * 0.35f }, { s * 0.7f, s * 0.5f }));
            }
            ++potIdx;
        } else if (type == "park_fountain") {
            appendQuad(structuresVA, sf::FloatRect({ px, py }, { TILE_SIZE * 2.0f, TILE_SIZE * 2.0f }), getUrbanFrame("park_fountain"));
            colliders.push_back(sf::FloatRect({ px + TILE_SIZE * 0.25f, py + TILE_SIZE * 0.25f }, { TILE_SIZE * 1.5f, TILE_SIZE * 1.5f }));
        } else if (type == "park_lamp") {
            constexpr float s = TILE_SIZE * 0.85f;
            const float ox = px + (TILE_SIZE - s) * 0.5f;
            const float oy = py + (TILE_SIZE - s) * 0.5f;
            appendQuad(structuresVA, sf::FloatRect({ ox, oy }, { s, s }), getUrbanFrame("park_lamp"));
        } else if (type == "park_pedestal") {
            appendQuad(structuresVA, sf::FloatRect({ px, py }, { TILE_SIZE, TILE_SIZE }), getUrbanFrame("park_pedestal"));
            colliders.push_back(sf::FloatRect({ px + TILE_SIZE * 0.25f, py + TILE_SIZE * 0.3f }, { TILE_SIZE * 0.5f, TILE_SIZE * 0.55f }));
        } else if (type == "street_lamp") {
            constexpr float s = TILE_SIZE * 0.85f;
            const float ox = px + (TILE_SIZE - s) * 0.5f;
            const float oy = py + (TILE_SIZE - s) * 0.5f;
            appendQuad(structuresVA, sf::FloatRect({ ox, oy }, { s, s }), getUrbanFrame("prop_streetlight"));
        } else if (type == "bench") {
            constexpr float s = TILE_SIZE * 0.68f;
            const float ox = px + (TILE_SIZE - s) * 0.5f;
            const float oy = py + (TILE_SIZE - s) * 0.5f;
            appendQuad(structuresVA, sf::FloatRect({ ox, oy }, { s, s }), getUrbanFrame("prop_bench"));
            colliders.push_back(sf::FloatRect({ ox + s * 0.1f, oy + s * 0.35f }, { s * 0.8f, s * 0.45f }));
        } else if (type == "hydrant") {
            constexpr float s = TILE_SIZE * 0.45f;
            const float ox = px + (TILE_SIZE - s) * 0.5f;
            const float oy = py + (TILE_SIZE - s) * 0.5f;
            appendQuad(structuresVA, sf::FloatRect({ ox, oy }, { s, s }), getUrbanFrame("prop_hydrant"));
            colliders.push_back(sf::FloatRect({ ox + s * 0.25f, oy + s * 0.25f }, { s * 0.5f, s * 0.55f }));
        } else if (type == "trash_can") {
            constexpr float s = TILE_SIZE * 0.52f;
            const float ox = px + (TILE_SIZE - s) * 0.5f;
            const float oy = py + (TILE_SIZE - s) * 0.5f;
            appendQuad(structuresVA, sf::FloatRect({ ox, oy }, { s, s }), getUrbanFrame("prop_trash_can"));
            colliders.push_back(sf::FloatRect({ ox + s * 0.2f, oy + s * 0.2f }, { s * 0.6f, s * 0.65f }));
        } else if (type == "vending_machine") {
            const std::string vmName = ((ptx + pty) % 2 == 0) ? "vending_drinks" : "vending_snacks";
            const sf::IntRect r = getVendorFrame(vmName);
            const float w = r.size.x * 2.1f;
            const float h = r.size.y * 2.1f;
            const float ox = px + (TILE_SIZE - w) * 0.5f;
            const float oy = py + (TILE_SIZE - h) * 0.5f;
            appendQuad(vendorsVA, sf::FloatRect({ ox, oy }, { w, h }), r);
            colliders.push_back(sf::FloatRect({ ox + 3.0f, oy + h * 0.35f }, { w - 6.0f, h * 0.6f }));
        } else if (type == "parked_car") {
            const bool pTop = (tileAt(ptx, pty - 1) == 7);
            const bool pBot = (tileAt(ptx, pty + 1) == 7);
            const bool horiz = !((!pBot && pTop) || (!pTop && pBot));
            const sf::IntRect r = getExtraFrame(carNames[carIdx++ % 3]);
            const float w = std::floor((horiz ? r.size.y : r.size.x) * 2.1f);
            const float h = std::floor((horiz ? r.size.x : r.size.y) * 2.1f);
            const sf::FloatRect dest({ std::floor(px + (TILE_SIZE - w) * 0.5f), std::floor(py + (TILE_SIZE - h) * 0.5f) }, { w, h });
            appendQuad(extrasVA, dest, r, horiz);
            colliders.push_back(dest);
        }
    }

    auto addPlusProp = [&](int tx, int ty, const std::string& name, float scale, bool solid) {
        const sf::IntRect r = getPropsPlusFrame(name);
        const float w = r.size.x * scale;
        const float h = r.size.y * scale;
        const float ox = tx * TILE_SIZE + (TILE_SIZE - w) * 0.5f;
        const float oy = ty * TILE_SIZE + (TILE_SIZE - h) * 0.5f;
        appendQuad(propsPlusVA, sf::FloatRect({ ox, oy }, { w, h }), r);
        if (solid)
            colliders.push_back(sf::FloatRect({ ox + 4.0f, oy + h * 0.4f }, { w - 8.0f, h * 0.55f }));
        markOccupied(tx, ty);
    };

    for (int y = 2; y < mapH - 2; ++y) {
        for (int x = 2; x < mapW - 2; ++x) {
            const int gid = tileAt(x, y);
            if ((gid != 0 && gid != 8) || isOccupied(x, y)) continue;

            const bool bldgAbove = buildingBaseTile[static_cast<std::size_t>((y - 1) * mapW + x)];
            const bool roadBelow = isStreetId(tileAt(x, y + 1));
            const bool roadRight = isStreetId(tileAt(x + 1, y));

            if (gid == 8 && (x + y) % 5 == 0 && (tileAt(x, y - 1) == 0 || tileAt(x, y + 1) == 0)) {
                if ((x + y) % 10 == 0) {
                    const bool isBbq = ((x / 2 + y) % 2 == 0);
                    const sf::IntRect stallR = getVendorFrame(isBbq ? "food_stall_bbq" : "food_stall_drinks");
                    const float sw = stallR.size.x * 2.1f;
                    const float sh = stallR.size.y * 2.1f;
                    const float sx = x * TILE_SIZE + (TILE_SIZE - sw) * 0.5f;
                    const float sy = y * TILE_SIZE + (TILE_SIZE - sh) * 0.5f;
                    appendQuad(vendorsVA, sf::FloatRect({ sx, sy }, { sw, sh }), stallR);
                    colliders.push_back(sf::FloatRect({ sx + 4.0f, sy + sh * 0.4f }, { sw - 8.0f, sh * 0.55f }));
                    markOccupied(x, y);

                    const sf::IntRect vendR = getVendorFrame(isBbq ? "vendor_cook" : "vendor_cashier");
                    const float vw = vendR.size.x * 2.0f;
                    const float vh = vendR.size.y * 2.0f;
                    appendQuad(vendorsVA, sf::FloatRect({ sx - vw * 0.45f, sy + sh - vh }, { vw, vh }), vendR);
                } else {
                    addPlusProp(x, y, "prop_flower_planter", 2.1f, true);
                }
            }

            else if (bldgAbove && gid == 0 && (x * 7 + y * 13) % 5 == 0) {
                const int pick = (x + y) % 4;
                if (pick == 0 || pick == 1) {
                    const bool isBbq = (pick == 0);
                    const sf::IntRect stallR = getVendorFrame(isBbq ? "food_stall_bbq" : "food_stall_drinks");
                    const float sw = stallR.size.x * 2.1f;
                    const float sh = stallR.size.y * 2.1f;
                    const float sx = x * TILE_SIZE + (TILE_SIZE - sw) * 0.5f;
                    const float sy = y * TILE_SIZE + (TILE_SIZE - sh) * 0.5f;
                    appendQuad(vendorsVA, sf::FloatRect({ sx, sy }, { sw, sh }), stallR);
                    colliders.push_back(sf::FloatRect({ sx + 4.0f, sy + sh * 0.4f }, { sw - 8.0f, sh * 0.55f }));
                    markOccupied(x, y);

                    const sf::IntRect vendR = getVendorFrame(isBbq ? "vendor_cook" : "vendor_cashier");
                    const float vw = vendR.size.x * 2.0f;
                    const float vh = vendR.size.y * 2.0f;
                    appendQuad(vendorsVA, sf::FloatRect({ sx - vw * 0.45f, sy + sh - vh }, { vw, vh }), vendR);
                } else if (pick == 2) {
                    const sf::IntRect vr = getVendorFrame(((x + y) % 2 == 0) ? "vending_drinks" : "vending_snacks");
                    const float vw = vr.size.x * 2.1f;
                    const float vh = vr.size.y * 2.1f;
                    const float vx = x * TILE_SIZE + (TILE_SIZE - vw) * 0.5f;
                    const float vy = y * TILE_SIZE + (TILE_SIZE - vh) * 0.5f;
                    appendQuad(vendorsVA, sf::FloatRect({ vx, vy }, { vw, vh }), vr);
                    colliders.push_back(sf::FloatRect({ vx + 3.0f, vy + vh * 0.35f }, { vw - 6.0f, vh * 0.6f }));
                    markOccupied(x, y);
                } else {
                    addPlusProp(x, y, "prop_flower_planter", 2.1f, true);
                }
            }

            else if (gid == 0 && roadBelow && tileAt(x - 1, y) == 0 && tileAt(x + 1, y) == 0 && (x % 18 == 7) && (y % 2 == 1)) {
                addPlusProp(x, y, "prop_bus_stop", 2.0f, true);
            }

            else if (gid == 0 && roadBelow && roadRight && (x + y) % 4 == 0) {
                addPlusProp(x, y, ((x % 2 == 0) ? "prop_street_sign" : "prop_traffic_cone"), 2.0f, false);
            }
        }
    }

    unsigned int rng = 987654321u;
    auto nextRng = [&]() -> unsigned int {
        rng ^= rng << 13;
        rng ^= rng >> 17;
        rng ^= rng << 5;
        return rng;
    };
    for (int attempt = 0; attempt < 160; ++attempt) {
        const int rx = 2 + static_cast<int>(nextRng() % (mapW - 4));
        const int ry = 2 + static_cast<int>(nextRng() % (mapH - 4));
        if (tileAt(rx, ry) != 6 || isOccupied(rx, ry)) continue;

        const float jx = static_cast<float>(nextRng() % 41) - 20.0f;
        const float jy = static_cast<float>(nextRng() % 41) - 20.0f;
        const bool placeTree = (nextRng() % 4 == 0);
        if (placeTree) {
            const float s = TILE_SIZE * (0.85f + static_cast<float>(nextRng() % 25) * 0.01f);
            const float ox = rx * TILE_SIZE + (TILE_SIZE - s) * 0.5f + jx;
            const float oy = ry * TILE_SIZE + (TILE_SIZE - s) * 0.5f + jy;
            appendQuad(structuresVA, sf::FloatRect({ ox, oy }, { s, s }), getUrbanFrame(treeNames[nextRng() % treeNames.size()]));
            colliders.push_back(sf::FloatRect({ ox + s * 0.35f, oy + s * 0.55f }, { s * 0.3f, s * 0.3f }));
            markOccupied(rx, ry);
        } else {
            const float s = TILE_SIZE * (0.42f + static_cast<float>(nextRng() % 18) * 0.01f);
            const float ox = rx * TILE_SIZE + (TILE_SIZE - s) * 0.5f + jx;
            const float oy = ry * TILE_SIZE + (TILE_SIZE - s) * 0.5f + jy;
            appendQuad(structuresVA, sf::FloatRect({ ox, oy }, { s, s }), getUrbanFrame(bushNames[nextRng() % bushNames.size()]));
        }
    }

    for (int y = 1; y < mapH - 1; ++y) {
        for (int x = 1; x < mapW - 1; ++x) {
            if (tileAt(x, y) != 7 || isOccupied(x, y)) continue;
            const bool pTop = (tileAt(x, y - 1) == 7);
            const bool pBot = (tileAt(x, y + 1) == 7);
            const bool pLeft = (tileAt(x - 1, y) == 7);
            const bool pRight = (tileAt(x + 1, y) == 7);
            const bool adjStreet =
                isStreetId(tileAt(x, y - 1)) || isStreetId(tileAt(x, y + 1)) ||
                isStreetId(tileAt(x - 1, y)) || isStreetId(tileAt(x + 1, y));
            const bool drivewayNeck =
                (tileAt(x, y + 1) == 7 && isStreetId(tileAt(x, y + 2))) ||
                (tileAt(x, y - 1) == 7 && isStreetId(tileAt(x, y - 2))) ||
                (tileAt(x + 1, y) == 7 && isStreetId(tileAt(x + 2, y))) ||
                (tileAt(x - 1, y) == 7 && isStreetId(tileAt(x - 2, y)));
            if (adjStreet || drivewayNeck) continue;

            const bool vertStall = (!pBot && pTop) || (!pTop && pBot);
            const bool horizStall = !vertStall && ((!pLeft && pTop) || (!pRight && pTop));
            if (!vertStall && !horizStall) continue;

            for (int slot = 0; slot < 2; ++slot) {
                if ((nextRng() % 10) >= 4) continue;

                const sf::IntRect r = getExtraFrame(carNames[nextRng() % 3]);

                const bool rot90 = horizStall;
                const float w = std::floor((rot90 ? r.size.y : r.size.x) * 2.1f);
                const float h = std::floor((rot90 ? r.size.x : r.size.y) * 2.1f);
                const float nudge = static_cast<float>(nextRng() % 7) - 3.0f;
                const float cx = vertStall
                    ? (x * TILE_SIZE + (slot == 0 ? 0.25f : 0.75f) * TILE_SIZE)
                    : (x * TILE_SIZE + 0.5f * TILE_SIZE + nudge);
                const float cy = horizStall
                    ? (y * TILE_SIZE + (slot == 0 ? 0.25f : 0.75f) * TILE_SIZE)
                    : (y * TILE_SIZE + 0.5f * TILE_SIZE + nudge);

                const sf::FloatRect dest(
                    { std::floor(cx - w * 0.5f), std::floor(cy - h * 0.5f) },
                    { w, h }
                );
                appendQuad(extrasVA, dest, r, rot90);
                colliders.push_back(dest);
            }
            markOccupied(x, y);
        }
    }

    {
        sf::Image mmImg({ static_cast<unsigned int>(mapW * 3), static_cast<unsigned int>(mapH * 3) }, sf::Color(35, 38, 48));
        for (int y = 0; y < mapH; ++y) {
            for (int x = 0; x < mapW; ++x) {
                const int id = tileAt(x, y);
                sf::Color col(52, 56, 68);
                if (buildingBaseTile[static_cast<std::size_t>(y * mapW + x)]) col = sf::Color(28, 31, 40);
                else if (id == 1 || id == 2 || id == 3) col = sf::Color(98, 106, 124);
                else if (id == 4) col = sf::Color(118, 126, 144);
                else if (id == 6) col = sf::Color(55, 118, 62);
                else if (id == 7) col = sf::Color(72, 76, 92);
                else if (id == 8) col = sf::Color(168, 156, 138);

                for (int dy = 0; dy < 3; ++dy) {
                    for (int dx = 0; dx < 3; ++dx) {
                        mmImg.setPixel({ static_cast<unsigned int>(x * 3 + dx), static_cast<unsigned int>(y * 3 + dy) }, col);
                    }
                }
            }
        }
        (void)minimapTexture.loadFromImage(mmImg);
        minimapTexture.setSmooth(false);
    }
    return true;
}

void World::update(float dt, sf::Vector2f ambPosPx)
{
    constexpr float padPx = 42.0f;
    for (auto& b : buildings) {
        const bool isBehind = (ambPosPx.y < b.sortY) &&
            (ambPosPx.x >= b.visualBounds.position.x - padPx) &&
            (ambPosPx.x <= b.visualBounds.position.x + b.visualBounds.size.x + padPx) &&
            (ambPosPx.y >= b.visualBounds.position.y - padPx);

        const float targetAlpha = isBehind ? 105.0f : 255.0f;
        const float prevAlpha = b.alpha;
        b.alpha += (targetAlpha - b.alpha) * std::min(1.0f, 10.0f * dt);

        if (std::abs(b.alpha - prevAlpha) > 0.25f) {
            const std::uint8_t a = static_cast<std::uint8_t>(std::clamp(std::lround(b.alpha), 0L, 255L));
            const std::size_t vCount = b.va.getVertexCount();
            for (std::size_t i = 0; i < vCount; ++i) {
                b.va[i].color.a = a;
            }
            const std::size_t rCount = b.rooftopVA.getVertexCount();
            for (std::size_t i = 0; i < rCount; ++i) {
                b.rooftopVA[i].color.a = a;
            }
        }
    }
}

void World::draw(sf::RenderTarget& target, float ambY) const
{
    const sf::View& v = target.getView();
    const sf::Vector2f vc = v.getCenter();
    const sf::Vector2f vs = v.getSize();
    const sf::FloatRect camRect({ vc.x - vs.x * 0.5f - 160.0f, vc.y - vs.y * 0.5f - 200.0f }, { vs.x + 320.0f, vs.y + 400.0f });

    sf::RenderStates urbanStates;
    urbanStates.texture = &urbanTexture;
    sf::RenderStates parkStates;
    parkStates.texture = &parkTexture;
    sf::RenderStates plusStates;
    plusStates.texture = &propsPlusTexture;
    sf::RenderStates vendorStates;
    vendorStates.texture = &vendorsTexture;

    target.draw(groundVA, urbanStates);
    target.draw(parkVA, parkStates);
    target.draw(shadowVA);
    target.draw(structuresVA, urbanStates);
    target.draw(propsPlusVA, plusStates);
    target.draw(vendorsVA, vendorStates);

    for (const auto& b : buildings) {
        if (b.sortY <= ambY && b.visualBounds.findIntersection(camRect).has_value()) {
            target.draw(b.va, urbanStates);
            target.draw(b.rooftopVA, plusStates);
        }
    }

    sf::RenderStates extraStates;
    extraStates.texture = &extraTexture;
    target.draw(extrasVA, extraStates);
}

void World::drawOverlay(sf::RenderTarget& target, float ambY) const
{
    const sf::View& v = target.getView();
    const sf::Vector2f vc = v.getCenter();
    const sf::Vector2f vs = v.getSize();
    const sf::FloatRect camRect({ vc.x - vs.x * 0.5f - 160.0f, vc.y - vs.y * 0.5f - 200.0f }, { vs.x + 320.0f, vs.y + 400.0f });

    sf::RenderStates urbanStates;
    urbanStates.texture = &urbanTexture;
    sf::RenderStates plusStates;
    plusStates.texture = &propsPlusTexture;
    for (const auto& b : buildings) {
        if (b.sortY > ambY && b.visualBounds.findIntersection(camRect).has_value()) {
            target.draw(b.va, urbanStates);
            target.draw(b.rooftopVA, plusStates);
        }
    }
    target.draw(overlayVA, urbanStates);
}
