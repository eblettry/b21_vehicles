#pragma once
// STAND-IN, for building this public repository only. The real header is missing from the public sync of
// B21_Vehicles; this one is rebuilt from how src/Rails.inl, Vehicles.cpp and Fleet.cpp use it, so that the plugin
// compiles. Its field order and sizes are guesses: a rail provider (a trains mod) built against the real header must
// not be run with a DLL built from this one. Replace it with the real header once it is published.
#include <cstddef>
#include <cstdint>

// A rail engine's state, read from its provider each frame (RailEngine::read).
struct B21RailState
{
    float speed = 0;          // game units a second along the track; below 0 backing up
    float fuel = -1;          // 0..1, below 0: none shown
    std::uint32_t cars = 0;   // train cars behind it
    bool automatic = false;   // running itself to a station
};

// An engine a provider registers (RegisterRail).
struct B21RailEngine
{
    const char* plugin = nullptr;    // the provider's plugin, for its forms below
    std::uint32_t reference = 0;     // the engine's placed reference, local form ID
    std::uint32_t horn = 0;          // its horn SNDR, local form ID
    float topSpeed = 0;              // game units a second
    float chaseDistance = 0;
    bool hideDriver = false;
    bool diesel = false;             // fuel: oil, else fusion cores
    bool (*read)(std::uint32_t engine, B21RailState* out) = nullptr;
};

// Where the driver (and a helper) work a handcar's pump bar (RailPump).
struct B21RailPump
{
    struct Point { float x, y, z; };
    Point right{}, forward{};
    Point driverBar{}, helperBar{};
    std::uint32_t helper = 0;        // the helper actor's form ID, 0 none
};

// The driver's controls, read by the provider (RailControls).
struct B21RailControls
{
    float throttle = 0;
    bool brake = false;
    bool leave = false;
};

struct B21RailHandlers
{
    void (*enter)(std::uint32_t engine) = nullptr;
    void (*transfer)(std::uint32_t engine) = nullptr;
};

struct B21RailLights
{
    void (*toggle)(std::uint32_t engine) = nullptr;
    bool (*lit)(std::uint32_t engine) = nullptr;
};

struct B21RailOption
{
    const char* label = nullptr;
    const char* detail = nullptr;
    bool enabled = true;
};

// An entry in a parked engine's menu (AddRailAction): `chosen` runs at once, or `options` lists a page and `take` runs
// the one picked.
struct B21RailAction
{
    const char* label = nullptr;
    bool (*shown)(std::uint32_t engine) = nullptr;
    void (*chosen)(std::uint32_t engine) = nullptr;
    std::uint32_t (*options)(std::uint32_t engine, B21RailOption* rows, std::size_t capacity) = nullptr;
    void (*take)(std::uint32_t engine, std::uint32_t option) = nullptr;
};

struct B21Vehicles_RailApi
{
    std::uint32_t size;
    bool (*registerEngine)(const B21RailEngine* spec);
    bool (*begin)(std::uint32_t engine);
    bool (*controls)(std::uint32_t engine, B21RailControls* out);
    void (*end)(std::uint32_t engine);
    void (*pump)(std::uint32_t engine, const B21RailPump* bars);
    bool (*addAction)(const B21RailAction* spec);
    bool (*setHandlers)(const B21RailHandlers* handlers);
    bool (*setLights)(const B21RailLights* lights);
};

inline constexpr const char* kB21VehiclesRailApi = "B21_Vehicles_Rail";
