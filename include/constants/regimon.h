#ifndef GUARD_CONSTANTS_REGIMON_H
#define GUARD_CONSTANTS_REGIMON_H

// Regimon evolves once, for good. The first of these to be finished decides the form.
enum RegimonChallenge
{
    REGIMON_CHALLENGE_POWER,   // 5 knockouts with critical hits
    REGIMON_CHALLENGE_SPACE,   // 10 times: move first and knock out a foe at full health in one hit
    REGIMON_CHALLENGE_TIME,    // level up at midnight (from 12:00 to 12:59 AM)
    REGIMON_CHALLENGE_MIND,    // take 10 special hits without fainting
    REGIMON_CHALLENGE_SOUL,    // take a foe down with Destiny Bond
    REGIMON_CHALLENGE_REALITY, // win battles in 3 kinds of weather
};

#endif // GUARD_CONSTANTS_REGIMON_H
