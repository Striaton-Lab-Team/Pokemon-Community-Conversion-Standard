#include "GBPokemon.h"
#include "pccs_utils.h"
#include <cstring>
#include "Pokemon.h"

#if ACCESS_POKEDEX
#include "ptgb_save_data_manager.h"
#endif
#include <initializer_list>

#include <cstdio>

#define TRAINER_STRING_CONTROL_CHAR 0x5D
#define OT_SIZE 7

// Taken from PKHex PokeCrypto.cs
#define SIZE_1ULIST 69
#define SIZE_1JLIST 59
#define SIZE_1PARTY 44
#define SIZE_1STORED 33
#define SIZE_2ULIST 73
#define SIZE_2JLIST 63
#define SIZE_2PARTY 48
#define SIZE_2STORED 32

#define STRINGSIZE_JPN 6
#define STRINGSIZE_INT 11

// store these as UTF-8 strings
static const char *TRAINER_STRINGS[] = {
    "",
    "トレーナー",
    "TRAINER",
    "DRES.",
    "ALLEN.",
    "TRAINER",
    "", // enum is discontinuous, so we just leave this one blank
    "ENTREN.",
    "트레이너"
};

static void determinePKFileFormat(unsigned fileSize, bool &hasNames, bool &isJapanese)
{
    switch(fileSize)
    {
        case SIZE_1ULIST:
        case SIZE_2ULIST:
            isJapanese = false;
            hasNames = true;
            break;
        case SIZE_1JLIST:
        case SIZE_2JLIST:
            isJapanese = true;
            hasNames = true;
            break;
        default:
            isJapanese = false;
            hasNames = false;
            break;
    }
}

// This constructor fills all our convenience arrays
GBPokemon::GBPokemon()
{
    nicknameArrayPtr = nicknameArray;
    OTArrayPtr = OTArray;
    externalIndexNumberPtr = &externalIndexNumber;
    isBigEndian = true;
    generation = 0;
}

// This is used to load our data in from an array
void GBPokemon::loadData(Language nLang, const byte nDataArray[],
    const byte nNicknameArray[], const byte nOTArray[], byte nExternalIndexNum)
{
    memcpy(dataArrayPtr, nDataArray, dataArraySize);
    memcpy(nicknameArray, nNicknameArray, nicknameArraySize);
    memcpy(OTArray, nOTArray, OTArraySize);

    if (generation == 1)
    {
        externalIndexNumber = gen_1_index_array[nExternalIndexNum];
    }
    else
    {
        externalIndexNumber = nExternalIndexNum;
    }

    lang = nLang;
    updateValidity();
}

void GBPokemon::loadData(Language nLang, const byte pkFileData[], size_t pkFileDataSize)
{
    bool hasNames;
    bool isJapanese;
    determinePKFileFormat(pkFileDataSize, hasNames, isJapanese);

    // offset based on code in PKHex.
    // See:
    //- EntityFormat.GetFormatInternal()
    //- EntityFormat.GetFromBytes()
    //- PokeList1.readFromSingle()
    //- PokeList2.readFromSingle()
    //- PokeList1.ReadFromList()
    //- PokeList2.ReadFromList()
    // The ReadFromList() functions skip the first 3 bytes.
    // But this is only valid if the PK1 or PK2 is in the single-slot list format
    const unsigned bodyOffset = hasNames ? 3 : 0;
    const unsigned stringLength = isJapanese ? STRINGSIZE_JPN : STRINGSIZE_INT;
    const byte speciesIndex = pkFileData[1];

    const byte *body = pkFileData + bodyOffset;
    const byte *ot = body + (generation == 1 ? SIZE_1PARTY : SIZE_2PARTY);
    const byte *nickname = ot + stringLength;

    loadData(nLang, body, nickname, ot, speciesIndex);
}

// This is used to easily print out a Pokemon, when using a standard C++
// terminal
#if ON_GBA
#else
std::string GBPokemon::parentPrint(PokemonTables *pokeTable)
{
    pokeTable->load_input_charset(generation, ENGLISH);
    std::stringstream os;
    os << "Is valid: " << isValid << "\n"
       << "Species Index Number: " << getSpeciesIndexNumber() << "\n"
       << "Nickname: [";

    for (int i = 0; i < 10; i++)
    {
        os << "0x" << std::setfill('0') << std::setw(2) << std::right
           << std::hex << (int)nicknameArray[i] << (i < 9 ? ", " : "");
    }

    os << "] (";

    for (int i = 0; i < 10; i++)
    {
        os << (char)(pokeTable->input_charset[(int)nicknameArray[i]]);
    }

    os << ")" << "\n"
       << "Original Trainer: [";

    for (int i = 0; i < OT_SIZE; i++)
    {
        os << "0x" << std::setfill('0') << std::setw(2) << std::right
           << std::hex << (int)OTArray[i] << (i < 6 ? ", " : "");
    }

    os << "] (";

    for (int i = 0; i < OT_SIZE; i++)
    {
        os << (char)(pokeTable->input_charset[(int)OTArray[i]]);
    }

    os << ")" << "\n"
       << std::dec << "Trainer ID: " << getTrainerID() << "\n"
       << "Level: " << getLevel() << "\n"
       << "Exp: " << getExpPoints() << "\n"
       << "Moves: "
       << "\n\t" << getMove(0) << " (" << getPPTotal(0) << " PP, "
       << getPPUpNum(0) << " PP Ups" << ")"
       << "\n\t" << getMove(1) << " (" << getPPTotal(1) << " PP, "
       << getPPUpNum(1) << " PP Ups" << ")"
       << "\n\t" << getMove(2) << " (" << getPPTotal(2) << " PP, "
       << getPPUpNum(2) << " PP Ups" << ")"
       << "\n\t" << getMove(3) << " (" << getPPTotal(3) << " PP, "
       << getPPUpNum(3) << " PP Ups" << ")" << "\n"
       << "Is Shiny: " << getIsShiny() << "\n";
    return os.str();
}
#endif

u32 GBPokemon::getDV(Stat currStat)
{
    if (currStat == HP)
    {

        return ((getVar(DVs[ATTACK][generation - 1]) & 0x1) << 3) |
               ((getVar(DVs[DEFENSE][generation - 1]) & 0x1) << 2) |
               ((getVar(DVs[SPEED][generation - 1]) & 0x1) << 1) |
               ((getVar(DVs[SPECIAL][generation - 1]) & 0x1) << 0);
    }
    else
    {
        return getVar(DVs[currStat][generation - 1]);
    }
}

bool GBPokemon::setDV(Stat currStat, byte newVal)
{
    if (currStat == HP)
    {
        return setVar(DVs[ATTACK][generation - 1],
                   (getVar(DVs[ATTACK][generation - 1]) & 0b1110) |
                       ((newVal >> 3) & 0x1)) &&
               setVar(DVs[DEFENSE][generation - 1],
                   (getVar(DVs[DEFENSE][generation - 1]) & 0b1110) |
                       ((newVal >> 2) & 0x1)) &&
               setVar(DVs[SPEED][generation - 1],
                   (getVar(DVs[SPEED][generation - 1]) & 0b1110) |
                       ((newVal >> 1) & 0x1)) &&
               setVar(DVs[SPECIAL][generation - 1],
                   (getVar(DVs[SPECIAL][generation - 1]) & 0b1110) |
                       ((newVal >> 0) & 0x1));
    }
    else
    {
        return setVar(DVs[currStat][generation - 1], newVal);
    }
}

UnownLetter GBPokemon::getUnownLetter()
{
    if (getSpeciesIndexNumber() == 201)
    {
        byte letter = 0;
        letter |= ((getDV(ATTACK) & 0b0110) >> 1) << 6;
        letter |= ((getDV(DEFENSE) & 0b0110) >> 1) << 4;
        letter |= ((getDV(SPEED) & 0b0110) >> 1) << 2;
        letter |= ((getDV(SPECIAL) & 0b0110) >> 1) << 0;
        letter = letter / 10;
        return (UnownLetter)letter;
    }
    return NO_LETTER;
}

Gender GBPokemon::getGender(PokemonTables *pokeTable)
{
    byte index = getSpeciesIndexNumber();
    u32 threshold = pokeTable->get_gender_threshold(index, false);
    
    if (threshold == 255)
    {
        return GENDERLESS;
    }
    else
    {
        if (getDV(ATTACK) < threshold)
        {
            return FEMALE;
        }
        return MALE;
    }
}

Nature GBPokemon::getVirtualConsoleNature()
{
    return (Nature)(getExpPoints() % 25);
}

bool GBPokemon::getIsShiny()
{
    return ((getDV(ATTACK) & 0b0010) == 0b0010) && getDV(DEFENSE) == 10 &&
           getDV(SPEED) == 10 && getDV(SPECIAL) == 10;
}

bool GBPokemon::convertToGen3(PokemonTables *pokeTable, Gen3Pokemon *newPkmn, ConversionMethod method, bool sanitizeMythicals)
{
    if (!isValid)
    {
        return false;
    }

    bool valid =
        // Start with things that effect the PID
        convertSpeciesIndexNumber(newPkmn) && setRequestedLetter(newPkmn) &&
        setRequestedNature(newPkmn, method) && setRequestedGender(pokeTable, newPkmn) &&
        setRequestedAbility(pokeTable, newPkmn, method) && setRequestedSize(newPkmn, method) &&

        // Then set the PID and IVs
        generatePersonalityValueAndIVs(pokeTable, newPkmn, method, false) &&

        // Then set everything else
        convertTrainerID(newPkmn) && convertNickname(pokeTable, newPkmn) &&
        convertLanguage(newPkmn) && convertMiscFlags(newPkmn) &&
        convertTrainerNickname(pokeTable, newPkmn) && convertMarkings(newPkmn) &&
        convertItem(newPkmn) && convertEXP(pokeTable, newPkmn, method) &&
        convertFriendship(newPkmn) && convertMoves(pokeTable, newPkmn, method) &&
        convertEVs(newPkmn, method) && convertContestConditions(newPkmn) &&
        convertPokerus(newPkmn, method) && convertMetLocation(newPkmn, method) &&
        convertMetLevel(pokeTable, newPkmn, method) && convertGameOfOrigin(newPkmn, method) &&
        convertPokeball(newPkmn) && convertTrainerGender(newPkmn, method) &&
        convertAbilityFlag(pokeTable, newPkmn) && convertRibbonsAndObedience(newPkmn, method) && convertShininess(newPkmn);

    if ((getSpeciesIndexNumber() == MEW || getSpeciesIndexNumber() == CELEBI))
    {
        switch (method)
        {
            case FAITHFUL:
                sanitizeMythicals = false;
            break;
            case VIRTUAL:
                sanitizeMythicals = true;
            break;
            
            case LEGAL:
            default:
                // Use the sanitize variable that was passed in
            break;
        }
    
        if (sanitizeMythicals)
        {
            // Modify the required data for the event
            valid &= loadEvent(pokeTable, newPkmn, method);
        }
    }

    newPkmn->isValid = valid;
    return valid;
};

bool GBPokemon::loadEvent(PokemonTables *pokeTable, Gen3Pokemon *newPkmn, ConversionMethod method)
{
    bool valid = generatePersonalityValueAndIVs(pokeTable, newPkmn, method, true) &&
                 convertEVs(newPkmn, method);
    if (!valid)
    {
        return false;
    }
    if (getSpeciesIndexNumber() == MEW)
    {
        newPkmn->setGameOfOrigin(RUBY);
        newPkmn->setFatefulEncounterObedience(true);
        newPkmn->setMetLocation(0xFF); // Fateful Encounter
        newPkmn->setLevelMet(10);
        newPkmn->setSecretID(00000);
        newPkmn->setOriginalTrainerGender(newPkmn->getNextRand_u32() >> 16);
        if (newPkmn->getExpPoints() < 560) // 560 is level 10 for Mew
        {
            newPkmn->setExpPoints(560);
        }

        byte jpnOT[] = {0x6A, 0x95, 0x53, 0xFF, 0xFF, 0xFF, 0xFF};
        byte engOT[] = {0xBB, 0xE9, 0xE6, 0xD5, 0xFF, 0x00, 0x00};

        switch (getLanguage())
        {
        case JAPANESE:
        case KOREAN:
            newPkmn->setTrainerID(50716);
            newPkmn->setOTArray(jpnOT, 7);
            break;
        case ENGLISH:
        case FRENCH:
        case ITALIAN:
        case GERMAN:
        case SPANISH:
        default:
            newPkmn->setTrainerID(20078);
            newPkmn->setOTArray(engOT, 7);
            break;
        }
    }
    else if (getSpeciesIndexNumber() == CELEBI)
    {
        newPkmn->setGameOfOrigin(RUBY);
        newPkmn->setFatefulEncounterObedience(false);
        newPkmn->setMetLocation(0xFF); // Fateful Encounter
        newPkmn->setSecretID(0);
        newPkmn->setOriginalTrainerGender(newPkmn->getNextRand_u32() >> 16);

        byte jpnOT[] = {0x70, 0x62, 0x78, 0x7E, 0xFF, 0x00, 0x00};
        byte engOT[] = {0xA2, 0xA1, 0x00, 0xBB, 0xC8, 0xC3, 0xD0};

        switch (getLanguage())
        {
        case JAPANESE:
        case KOREAN:
            newPkmn->setLevelMet(10);
            if (newPkmn->getExpPoints() < 560) // 560 is level 10 for Celebi
            {
                newPkmn->setExpPoints(560);
            }
            newPkmn->setTrainerID(60720);
            newPkmn->setOTArray(jpnOT, 7);
            break;
        case ENGLISH:
        case FRENCH:
        case ITALIAN:
        case GERMAN:
        case SPANISH:
        default:
            newPkmn->setLanguage(ENGLISH);
            newPkmn->setLevelMet(70);
            if (newPkmn->getExpPoints() <
                344960) // 344960 is level 70 for Celebi
            {
                newPkmn->setExpPoints(344960);
            }
            newPkmn->setTrainerID(10);
            newPkmn->setOTArray(engOT, 7);
            break;
        }
    }

    int val = getExpPoints();
    if (val < 560) // Mew and Celebi are both Medium Slow, 560 is level 10
    {
        newPkmn->setExpPoints(560);
    }
    return true;
}

void GBPokemon::updateValidity()
{
    byte currSpeciesIndexNumber = getSpeciesIndexNumber();
    isValid = (currSpeciesIndexNumber <=
                       CELEBI && // Checks if the Pokemon is beyond the spported
                                 // Pokemon, excluding Treecko onward for now
                !(currSpeciesIndexNumber == 0 && generation == 2) && 
                // Don't allow MissingNo. (0x00) if it is from Gen 2.
               currSpeciesIndexNumber ==
                   externalIndexNumber && // Checks that the Pokemon isn't a
                                          // hybrid or an egg
               getHeldItem() ==
                   0 // Makes sure the current Pokemon doesn't have a held item
    );
};

bool GBPokemon::externalConvertNickname(PokemonTables *pokeTable, byte outputArray[])
{

    pokeTable->load_input_charset(generation, getLanguage());
    pokeTable->load_gen3_charset(getLanguage());
    for (int i = 0; i < 10; i++)
    {
        if(nicknameArray[i] == POKEGB_STRING_TERMINATOR)
        {
            outputArray[i] = POKEGBA_STRING_TERMINATOR;
            break;
        }
        else
        {
            outputArray[i] = pokeTable->get_gen_3_char(
                pokeTable->input_charset[nicknameArray[i]]);
        }
    }
    outputArray[10] = POKEGBA_STRING_TERMINATOR;
    return true;
};


u32 GBPokemon::getIndividualDataChecksum()
{
    u32 out = 
    getDV(ATTACK)   << 0  |
    getDV(DEFENSE)  << 4  |
    getDV(SPEED)    << 8  |
    getDV(SPECIAL)  << 12 |
    getTrainerID()  << 16;

    for(int i = 0; i < 4; i++)
    {
        out ^= getSpeciesIndexNumber() << (i * 8);
    }
    return out;
}

bool GBPokemon::generatePersonalityValueAndIVs(PokemonTables *pokeTable, Gen3Pokemon *newPkmn, ConversionMethod method, bool isEvent)
{
    switch(method)
    {
        case FAITHFUL:
        case LEGAL:
        // The goal here is to maintain the DVs as IVs, just doubled and maybe +1, unless they are events
        {
            RNGMethod currMethod;
            for (int methodsIndex = 0; methodsIndex < (getIsWildEncounter() ? NUM_RNG_METHODS : 1); methodsIndex++)
            {
                if (getIsWildEncounter())
                {
                    currMethod = (RNGMethod)methodsIndex;
                }
                else
                {
                    currMethod = ABCD; // This is the most common one for static encounters, and should be all we need.
                }
                newPkmn->currRand = getIndividualDataChecksum();
                u32 seeds[12];

                int currRand = newPkmn->getNextRand_u16() & 0b111111;
                int currSeed = newPkmn->getNextRand_u16() & 0b1111;
                for(int count = 0; count < 64; count++)
                {
                    u16 IVBits[2] = {0};
                    int val;
                    for (int i = 0; i < 6; i++)
                    {
                        val = getDV((Stat)(i < 5 ? i : 4)) * 2;
                        val |= ((currRand >> i) & 0b1);
                        IVBits[i / 3] |= (val & 0x1F) << (5 * (i % 3));
                    }
                    int num;
                    if (getIsHatchable() || (getIsMythical() && isEvent))
                    {
                        num = INT32_MAX;
                    }
                    else
                    {
                        num = PCCSUtils::reverseIVToSeed(IVBits[0], IVBits[1], seeds, currMethod);
                    }

                    for (int i = 0; i < 16; i++)
                    {
                        if (currSeed < num || num == INT32_MAX)
                        {
                            if (getIsMythical() && isEvent)
                            {
                                newPkmn->currRand &= 0xFFFF; // Truncate for the event
                            
                            }
                            else if(!getIsHatchable())
                            {
                                newPkmn->currRand = seeds[currSeed];
                            }
                            
                            u16 pidLow = newPkmn->getNextRand_u16();
                            if (currMethod == A_CDE)
                            {
                                newPkmn->getNextRand_u16();
                            }
                            u16 pidHigh = newPkmn->getNextRand_u16();
                            u32 pid;
                            if(getReversesPID())
                            {
                                pid = pidHigh | (pidLow << 16);
                            }
                            else
                            {
                                pid = pidLow | (pidHigh << 16);
                            }

                            newPkmn->setPersonalityValue(pid);
                            if(
                                newPkmn->getAbilityFromPersonalityValue() == newPkmn->internalAbility &&
                                newPkmn->getUnownLetter() == newPkmn->internalUnownLetter &&
                                newPkmn->getNature() == newPkmn->internalNature &&
                                newPkmn->getGender(pokeTable) == newPkmn->internalGender &&
                                newPkmn->getSize() == newPkmn->internalSize &&
                                (!newPkmn->getIsNido() || ((newPkmn->getPersonalityValue() & 0x8000) >> 15) == newPkmn->getSpeciesIndexNumber() >= NIDORAN_M) // Check that the egg generation of the Nido's is correct
                            )
                            {
                                if (getIsHatchable()){
                                    newPkmn->setIV(HP, (IVBits[0] >> 0) & 0b11111);
                                    newPkmn->setIV(ATTACK, (IVBits[0] >> 5) & 0b11111);
                                    newPkmn->setIV(DEFENSE, (IVBits[0] >> 10) & 0b11111);
                                    newPkmn->setIV(SPEED, (IVBits[1] >> 0) & 0b11111);
                                    newPkmn->setIV(SPECIAL_ATTACK, (IVBits[1] >> 5) & 0b11111);
                                    newPkmn->setIV(SPECIAL_DEFENSE, (IVBits[1] >> 10) & 0b11111);
                                    return true;
                                }
                                else
                                {
                                                                        
                                    if (currMethod == AB_DE)
                                    {
                                        newPkmn->getNextRand_u16();
                                    }

                                    u16 IVSeed;
                                    IVSeed = newPkmn->getNextRand_u16() & (getIsRoamer() ? 0xFF : 0xFFFFFFFF);
                                    newPkmn->setIV(HP, (IVSeed >> 0) & 0b11111);
                                    newPkmn->setIV(ATTACK, (IVSeed >> 5) & 0b11111);
                                    newPkmn->setIV(DEFENSE, (IVSeed >> 10) & 0b11111);

                                    if (currMethod == ABC_E)
                                    {
                                        newPkmn->getNextRand_u16();
                                    }

                                    IVSeed = newPkmn->getNextRand_u16() & (getIsRoamer() ? 0 : 0xFFFFFFFF);
                                    newPkmn->setIV(SPEED, (IVSeed >> 0) & 0b11111);
                                    newPkmn->setIV(SPECIAL_ATTACK, (IVSeed >> 5) & 0b11111);
                                    newPkmn->setIV(SPECIAL_DEFENSE, (IVSeed >> 10) & 0b11111);
                                    return true;
                                }

                            }
                        }
                        currSeed = ((currSeed * 5) + 1) % 16;
                    }
                    currRand = ((currRand * 17) + 23) % 64;
                }
            }
        }
        return false;

        case VIRTUAL:
        // The goal here is to set 3 (or 5) of the IVs to be perfect.
        // First, we roll which IVs should be perfect. From there we fill each non-perfect IV with a random value, and reverse the RNG.
        // If we get a match, great. If we don't, re roll the non-perfect IVs, up to 4 times per non-perfect IV we have.
        // If none of those match, roll which IVs should be perfect again.

        // THIS IS NOT FINISHED, DO NOT USE!!!
        return false;
        {
        #define MAX_ROLLS_PER_IV 4
            int numPerfect = 3;
            u32 seeds[3];

            while(true)
            {
                bool perfIVs[6] = {};
                for (int i = 0; i < numPerfect; i++)
                {
                    u32 rand;
                    do
                    {
                        rand = getPureRand();
                    }
                    while(perfIVs[rand % 6]);
                    perfIVs[rand % 6] = true;
                }
                for (int rolls = 0; rolls < MAX_ROLLS_PER_IV * (6 - numPerfect); rolls++)
                {
                    u16 IVSeeds[2] = {0};
                    int val;
                    for (int i = 0; i < 6; i++)
                    {
                        if (perfIVs[i])
                        {
                            val = 31;
                        }
                        else
                        {
                            val = getPureRand() % 32;
                        }
                        IVSeeds[i / 3] |= (val & 0x1F) << (5 * (i % 3));
                    }
                    int num;
                    if (getIsHatchable())
                    {
                        num = INT32_MAX;
                    }
                    else
                    {
                        num = PCCSUtils::reverseIVToSeed(IVSeeds[0], IVSeeds[1], seeds, ABCD);
                    }

                    for (int i = 0; i < num; i++)
                    {
                        u32 pidLowSeed;
                        if (getIsHatchable())
                        {
                            pidLowSeed = getPureRand();
                        }
                        else
                        {
                            pidLowSeed = seeds[i];
                        }
                        
                        u16 pidLow = pidLowSeed >> 16;
                        newPkmn->currRand = pidLowSeed;
                        u16 pidHigh = newPkmn->getNextRand_u16();
                        u32 pid = pidLow | (pidHigh << 16);

                        newPkmn->setPersonalityValue(pid);
                        if(
                            newPkmn->getAbilityFromPersonalityValue() == newPkmn->internalAbility &&
                            newPkmn->getUnownLetter() == newPkmn->internalUnownLetter &&
                            newPkmn->getNature() == newPkmn->internalNature &&
                            newPkmn->getGender(pokeTable) == newPkmn->internalGender &&
                            newPkmn->getSize() == newPkmn->internalSize
                        )
                        {
                            u16 IVSeed;
                            IVSeed = newPkmn->getNextRand_u16();
                            newPkmn->setIV(HP, (IVSeed >> 0) & 0b11111);
                            newPkmn->setIV(ATTACK, (IVSeed >> 5) & 0b11111);
                            newPkmn->setIV(DEFENSE, (IVSeed >> 10) & 0b11111);
                            IVSeed = newPkmn->getNextRand_u16();
                            newPkmn->setIV(SPEED, (IVSeed >> 0) & 0b11111);
                            newPkmn->setIV(SPECIAL_ATTACK, (IVSeed >> 5) & 0b11111);
                            newPkmn->setIV(SPECIAL_DEFENSE, (IVSeed >> 10) & 0b11111);
                            return true;
                        }
                    }
                }
            }
        }
        
        default:
        // The original method set the IVs after the PID
        {
            newPkmn->currRand = getPureRand();
            u32 pid = 0;
            u16 seedA = 0;
            u16 seedB = 0;
            do
            {
                if (isEvent)
                {            
                    newPkmn->currRand &= 0xFFFF; // Restrict the seed to 16 bits
                }
                seedA = newPkmn->getNextRand_u16();
                seedB = newPkmn->getNextRand_u16();
                pid = seedB | (seedA << 16); // This is backwards, but kept to maintain what it was ORIGINAL(ly)
                newPkmn->setPersonalityValue(pid);
            } while (!(
                newPkmn->getAbilityFromPersonalityValue() == newPkmn->internalAbility &&
                newPkmn->getUnownLetter() == newPkmn->internalUnownLetter &&
                newPkmn->getNature() == newPkmn->internalNature &&
                newPkmn->getGender(pokeTable) == newPkmn->internalGender &&
                newPkmn->getSize() == newPkmn->internalSize)
            );

            u16 IVSeed;
            IVSeed = newPkmn->getNextRand_u16();
            newPkmn->setIV(HP, (IVSeed >> 0) & 0b11111);
            newPkmn->setIV(ATTACK, (IVSeed >> 5) & 0b11111);
            newPkmn->setIV(DEFENSE, (IVSeed >> 10) & 0b11111);
            IVSeed = newPkmn->getNextRand_u16();
            newPkmn->setIV(SPEED, (IVSeed >> 0) & 0b11111);
            newPkmn->setIV(SPECIAL_ATTACK, (IVSeed >> 5) & 0b11111);
            newPkmn->setIV(SPECIAL_DEFENSE, (IVSeed >> 10) & 0b11111);
        }
        return true;
    }
};

bool GBPokemon::convertTrainerID(Gen3Pokemon *newPkmn)
{
    newPkmn->setTrainerID(getTrainerID());
    return true;
}

bool GBPokemon::convertNickname(PokemonTables *pokeTable, Gen3Pokemon *newPkmn)
{
    if (getLanguage() == KOREAN)
    {
        pokeTable->load_jpn_names();
        u16 jpn_name[6];
        byte out_name[6];
        pokeTable->get_japanese_name(getSpeciesIndexNumber(), jpn_name);
        pokeTable->load_input_charset(generation, JAPANESE);
        pokeTable->load_gen3_charset(getLanguage());
        for (int i = 0; i < 6; i++)
        {
            out_name[i] = pokeTable->get_gen_3_char(jpn_name[i]);
        }
        newPkmn->setNicknameArray(out_name, 6);
        return true;
    }
    else
    {
        pokeTable->load_input_charset(generation, getLanguage());
        pokeTable->load_gen3_charset(getLanguage());

        bool terminatorHit = false;
        for (int i = 0; i < 10; i++)
        {
            if(nicknameArray[i] == POKEGB_STRING_TERMINATOR || terminatorHit)
            {
                newPkmn->setNicknameLetter(i, POKEGBA_STRING_TERMINATOR);
                terminatorHit = true;
            }
            else
            {
                newPkmn->setNicknameLetter(i, pokeTable->get_gen_3_char(pokeTable->input_charset[nicknameArray[i]]));
            }
        }
        return true;
    }
};

bool GBPokemon::convertLanguage(Gen3Pokemon *newPkmn)
{
    if (getLanguage() == KOREAN)
    {
        newPkmn->setLanguage(JAPANESE);
    }
    else
    {
        newPkmn->setLanguage(getLanguage());
    }
    return true;
}

bool GBPokemon::convertMiscFlags(Gen3Pokemon *newPkmn)
{
    newPkmn->setIsBadEgg(false);
    newPkmn->setHasSpecies(true);
    newPkmn->setUseEggName(false);
    newPkmn->setIsEgg(false);
    return true;
}

bool GBPokemon::convertTrainerNickname(PokemonTables *pokeTable, Gen3Pokemon *newPkmn)
{

    if (getLanguage() == KOREAN)
    {
        byte new_name[7] = {0x8B, 0xAE, 0x79, 0x95, 0xFF, 0x00, 0x00}; // ゴールド Gold, name of the player character in Gold/Silver
        newPkmn->setOTArray(new_name, 7);
        return true;
    }
    else
    {
        pokeTable->load_input_charset(generation, getLanguage());
        pokeTable->load_gen3_charset(getLanguage());

        /*
        * So... in-game trades just put 0x5D 0x50 as the first 2 bytes of the OT name.
        * 0x5D is a control character that gets drawn as TRAINER (or a translation of it)
        *
        * But we actually need to replace it with such a string when we convert to gen 3,
        * because gen3 doesn't support it!
        */
        if(OTArray[0] == TRAINER_STRING_CONTROL_CHAR && OTArray[1] == POKEGB_STRING_TERMINATOR)
        {
            const char *curTrainerString = TRAINER_STRINGS[static_cast<int>(getLanguage())];
            u16 codepoint;
            u32 numBytes;

            // fill the OT array with the terminator first.
            memset(OTArray, POKEGB_STRING_TERMINATOR, OT_SIZE);

            // Now convert the hardcoded TRAINER variant string into the OT array.
            for(unsigned i = 0; i < OT_SIZE; ++i)
            {
                if(*curTrainerString == '\0')
                {
                    break;
                }

                numBytes = convert_utf8_to_utf16_char((const u8*)(curTrainerString), codepoint);
                curTrainerString += numBytes;

                OTArray[i] = get_char_from_charset(pokeTable->input_charset, codepoint);
            }
        }

        bool terminatorHit = false;
        for (int i = 0; i < OT_SIZE; i++)
        {
            if(OTArray[i] == POKEGB_STRING_TERMINATOR || terminatorHit)
            {
                newPkmn->setOTLetter(i, POKEGBA_STRING_TERMINATOR);
                terminatorHit = true;
            }
            else
            {
                newPkmn->setOTLetter(i, pokeTable->get_gen_3_char(pokeTable->input_charset[OTArray[i]]));
            }
        }
        return true;
    }
};

bool GBPokemon::convertMarkings(Gen3Pokemon *newPkmn)
{
    newPkmn->setMarkings(0b0000);
    return true;
}

bool GBPokemon::convertSpeciesIndexNumber(Gen3Pokemon *newPkmn)
{
    switch (getSpeciesIndexNumber())
    {
    case TREECKO:
        newPkmn->setSpeciesIndexNumber(0x115);
        break;
    case MISSINGNO:
        newPkmn->setSpeciesIndexNumber(PORYGON);
        break;
    default:
        newPkmn->setSpeciesIndexNumber(getSpeciesIndexNumber());
        break;
    }
    return true;
}

bool GBPokemon::convertItem(Gen3Pokemon *newPkmn)
{
#if ACCESS_POKEDEX
    if (getSpeciesIndexNumber() == MISSINGNO)
    {
        newPkmn->setHeldItem(ENIGMA_BERRY);
        if (!is_caught(MISSINGNO))
        {
            set_caught(MISSINGNO);
        }
    }
    else if (!is_caught(getSpeciesIndexNumber()))
    {
        newPkmn->setHeldItem(RARE_CANDY);
        set_caught(getSpeciesIndexNumber());
    }
    else
    {
        newPkmn->setHeldItem(NONE);
    }
#else
    newPkmn->setHeldItem(NONE);
#endif
    return true;
}

bool GBPokemon::convertEXP(PokemonTables *pokeTable, Gen3Pokemon *newPkmn, ConversionMethod method)
{
    // As per Poke Transporter, the level will be based on the level value, not
    // the EXP 
    
    // Make sure Level is not over 100
    int speciesIndex = getSpeciesIndexNumber();
    int currLevel = getLevel();
    bool truncateEXP = false;

    switch(method)
    {
        case VIRTUAL:
        default:
            truncateEXP = true;
        break;

        case FAITHFUL:
        case LEGAL:
            truncateEXP = false;
        break;
    }

    if (currLevel > 100)
    {
        currLevel = 100;
        truncateEXP = true;
    }
    
    if (truncateEXP)
    {
        // Truncate the EXP down to the current level
        pokeTable->load_exp_groups();
        switch (pokeTable->EXP_GROUPS[speciesIndex])
        {
        case EXP_FAST:
            newPkmn->setExpPoints((4 * (currLevel * currLevel * currLevel)) / 5);
            break;

        default: // This should never hit, but leave it so that the compiler isn't mad.
        case EXP_MED_FAST:
            newPkmn->setExpPoints(currLevel * currLevel * currLevel);
            break;

        case EXP_MED_SLOW:
        {
            // This function has the Experience Underflow Glitch, so double check for that
            int val = ((6 * currLevel * currLevel * currLevel) / 5) -
                                (15 * currLevel * currLevel) + (100 * currLevel) -
                                140;
            if (val < 0)
            {
                val = 0;
            }
            newPkmn->setExpPoints(val);
        }
            break;

        case EXP_SLOW:
            newPkmn->setExpPoints((5 * (currLevel * currLevel * currLevel)) / 4);
            break;
        }
    }
    else
    {
        newPkmn->setExpPoints(getExpPoints());
    }
    return true;
};

bool GBPokemon::convertFriendship(Gen3Pokemon *newPkmn)
{
    newPkmn->setFriendship(70);
    return true;
}

bool GBPokemon::convertMoves(PokemonTables *pokeTable, Gen3Pokemon *newPkmn, ConversionMethod method)
{

    switch(method)
    {
        case LEGAL:
        default:
        {
            Species speciesIndexNum = (Species)getSpeciesIndexNumber();
            // Check that the moves are valid
            for (int i = 0; i < 4; i++)
            {
                if (pokeTable->can_learn_move(speciesIndexNum, getMove(i)) ||
                    (speciesIndexNum == SMEARGLE) || 
                    (speciesIndexNum == MISSINGNO) ||
                    (speciesIndexNum == TREECKO)) // Ignore Smeargle, MissingNo, and Treecko
                {
                    {
                        newPkmn->setMove(i, getMove(i));       // Add the move
                        newPkmn->setPPUpNum(i, getPPUpNum(i)); // Add the PP Bonuses
                    }
                }
            }

            // Make sure it has at least one move
            int count = 0;
            for (int i = 0; i < 4; i++)
            {
                count += (newPkmn->getMove(i) != 0);
            }
            if (count == 0)
            {
                newPkmn->setMove(0, pokeTable->get_earliest_move(speciesIndexNum));
            }

            // Bubble valid moves to the top
            int i, j;
            bool swapped;
            for (i = 0; i < 3; i++)
            {
                swapped = false;
                for (j = 0; j < 3 - i; j++)
                {
                    if (newPkmn->getMove(j) == 0 && newPkmn->getMove(j + 1) != 0)
                    {
                        // Move the move *and* PP bonus up if there is a blank space
                        newPkmn->setMove(j, newPkmn->getMove(j + 1));
                        newPkmn->setPPUpNum(j, newPkmn->getPPUpNum(j + 1));
                        newPkmn->setMove(j + 1, 0);
                        newPkmn->setPPUpNum(j + 1, 0);
                        swapped = true;
                    }
                }

                // If no two elements were swapped
                // by inner loop, then break
                if (swapped == false)
                    break;
            }
            break;
        }
        case FAITHFUL:
        case VIRTUAL:
            for (int i = 0; i < 4; i++)
            {
                newPkmn->setMove(i, getMove(i));       // Add the move
                newPkmn->setPPUpNum(i, getPPUpNum(i)); // Add the PP Bonuses
            }
        break;
    }

    // Restore the PP values
    pokeTable->load_power_points();
    for (int i = 0; i < 4; i++)
    {
        int move = newPkmn->getMove(i);
        newPkmn->setPPTotal(i,
            pokeTable->POWER_POINTS[move] +
                ((pokeTable->POWER_POINTS[move] / 5) * newPkmn->getPPUpNum(i)));
    }

    return true;
};

bool GBPokemon::convertEVs(Gen3Pokemon *newPkmn, ConversionMethod method)
{
    switch(method)
    {
        case VIRTUAL:
        default:
            for (int i = 0; i < 6; i++)
            {
                newPkmn->setEV((Stat)i, 0);
            }
        return true;
        
        case FAITHFUL:
        case LEGAL:
        {
            int evs[6];
            int total = 0;
            for (int i = 0; i < 5; i++)
            {
                int sqrt = 1;
                int statExp = getStatExp(Stat(i));
                while((sqrt * sqrt) < statExp)
                {
                    sqrt += 1;
                }
                evs[i] = (sqrt / 4) * 4; // This truncates it out to a multiple of 4
                total += evs[i];
            }
            evs[SPECIAL_DEFENSE] = evs[SPECIAL_ATTACK];
            total += evs[SPECIAL_DEFENSE];

            
            while(
                // Make sure we aren't over the max number of EVs
                total > 510 || 
                // Make sure there's no more than 255 in a given stat
                evs[HP] > 255 || evs[ATTACK] > 255 || evs[DEFENSE] > 255 || 
                evs[SPEED] > 255 || evs[SPECIAL_ATTACK] > 255 || evs[SPECIAL_DEFENSE] > 255)
            {
                // Pick the stat with the most EVs and lower it.
                int largestStat = 0;
                int largestValue = 0;
                for (int i = 0; i < 6; i++)
                {
                    if (evs[i] > largestValue)
                    {
                        largestStat = i;
                        largestValue = evs[i];
                    }
                }
                evs[largestStat] -= 4;
                total -= 4;
            }

        for (int i = 0; i < 6; i++)
            {
                newPkmn->setEV((Stat)i, evs[i]);
            }
        }
        return true;
    }
};

bool GBPokemon::convertContestConditions(Gen3Pokemon *newPkmn)
{
    for (int i = 0; i < 5; i++)
    {
        newPkmn->setContestCondition((Condition)i, 0);
    }
    newPkmn->setSheen(0);
    return true;
};

bool GBPokemon::convertPokerus(Gen3Pokemon *newPkmn, ConversionMethod method)
{
    switch (method)
    {
        case FAITHFUL:
        case LEGAL:
        default:
            newPkmn->setPokerusStrain(getPokerusStrain());
            newPkmn->setPokerusDaysRemaining(getPokerusDaysRemaining());
        return true;

        case VIRTUAL:
            newPkmn->setPokerusStrain(0);
            newPkmn->setPokerusDaysRemaining(0);
        return true;
    }
}

bool GBPokemon::convertMetLocation(Gen3Pokemon *newPkmn, ConversionMethod method)
{
    switch(method)
    {
        case FAITHFUL:
        case VIRTUAL:
        default:
            newPkmn->setMetLocation(FATEFUL_ENCOUNTER);
        return true;

        // Because we are Legal, all of these Pokemon will be from FRLG.
        // They would get overwritten upon reaching HGSS anyway
        case LEGAL:
            switch(newPkmn->getSpeciesIndexNumber())
            {
                // Mew and Celebi are not part of this because they will be overwitten by the event.
                case DITTO:
                    newPkmn->setMetLocation(ROUTE_14);
                break;
                case ARTICUNO:
                    newPkmn->setMetLocation(SEAFOAM_ISLANDS);
                break;
                case MOLTRES:
                    newPkmn->setMetLocation(MT_EMBER);
                break;
                case ZAPDOS:
                    newPkmn->setMetLocation(POWER_PLANT);
                break;
                case MEWTWO:
                    newPkmn->setMetLocation(CERULEAN_CAVE);
                break;
                case RAIKOU:
                    newPkmn->setMetLocation(ROUTE_10);
                break;
                case ENTEI:
                    newPkmn->setMetLocation(ROUTE_23);
                break;
                case SUICUNE:
                    newPkmn->setMetLocation(ROUTE_25);
                break;
                case LUGIA:
                    newPkmn->setMetLocation(KANTO_NAVEL_ROCK);
                break;
                case HO_OH:
                    newPkmn->setMetLocation(KANTO_NAVEL_ROCK);
                break;
                default:
                    newPkmn->setMetLocation(PALLET_TOWN);
                break;
                case UNOWN:
                    switch(newPkmn->getUnownLetter())
                    {
                        case UNOWN_A:
                        case UNOWN_QUESTION:
                            newPkmn->setMetLocation(MONEAN_CHAMBER);
                        break;
                        case UNOWN_C:
                        case UNOWN_D:
                        case UNOWN_H:
                        case UNOWN_U:
                        case UNOWN_O:
                            newPkmn->setMetLocation(LIPTOO_CHAMBER);
                        break;
                        case UNOWN_N:
                        case UNOWN_S:
                        case UNOWN_I:
                        case UNOWN_E:
                            newPkmn->setMetLocation(WEEPTH_CHAMBER);
                        break;
                        case UNOWN_P:
                        case UNOWN_J:
                        case UNOWN_L:
                        case UNOWN_R:
                        case UNOWN_Q:
                            newPkmn->setMetLocation(DILFORD_CHAMBER);
                        break;
                        case UNOWN_Y:
                        case UNOWN_G:
                        case UNOWN_T:
                        case UNOWN_F:
                        case UNOWN_K:
                            newPkmn->setMetLocation(SCUFIB_CHAMBER);
                        break;
                        case UNOWN_V:
                        case UNOWN_W:
                        case UNOWN_X:
                        case UNOWN_M:
                        case UNOWN_B:
                            newPkmn->setMetLocation(RIXY_CHAMBER);
                        break;
                        case UNOWN_Z:
                        case UNOWN_EXCLAMATION:
                            newPkmn->setMetLocation(VIAPOIS_CHAMBER);
                        break;
                        default:
                            // Should never hit, but just in case.
                            newPkmn->setMetLocation(TANOBY_CHAMBERS);
                        break;
                    }
                break;
            }
        return true;
    }
}

bool GBPokemon::convertMetLevel(PokemonTables *pokeTable, Gen3Pokemon *newPkmn, ConversionMethod method)
{
    switch(method)
    {
        case LEGAL:
        {
            u32 minLevel;
            u32 minExp;
            switch(newPkmn->getSpeciesIndexNumber())
            {
                case DITTO:
                    // Route 14
                    minLevel = 23;
                    minExp = 12167;
                break;
                case ARTICUNO: // Should never trigger, can't be caught normally below level 50
                    // Seafoam Islands
                    minLevel = 50;
                    minExp = 156250;
                break;
                case MOLTRES: // Should never trigger, can't be caught normally below level 50
                    // Mt. Ember
                    minLevel = 50;
                    minExp = 156250;
                break;
                case ZAPDOS: // Should never trigger, can't be caught normally below level 50
                    // Power Plant
                    minLevel = 50;
                    minExp = 156250;
                break;
                case MEWTWO: // Should never trigger, can't be caught normally below level 70
                    // Cerulean Cave
                    minLevel = 70;
                    minExp = 428750;
                break;
                case MEW: // Set met level to current level
                    minLevel = getLevel();
                    minExp = getExpPoints();
                break;
                case UNOWN:
                    // Tanoby Chambers(ish)
                    minLevel = 25;
                    minExp = 15625;
                break;
                case RAIKOU:
                    // Route 10 (Closest to the Power Plant)
                    minLevel = 50;
                    minExp = 156250;
                break;
                case ENTEI:
                    // Route 23 (Closest to Victory Road)
                    minLevel = 50;
                    minExp = 156250;
                break;
                case SUICUNE:
                    // Route 25 (Where it is caught in HGSS)
                    minLevel = 50;
                    minExp = 156250;
                break;
                case LUGIA:
                    // Navel Rock
                    minLevel = 70;
                    minExp = 428750;
                break;
                case HO_OH:
                    // Navel Rock
                    minLevel = 70;
                    minExp = 428750;
                break;
                case CELEBI: // Set met level to current level
                    minLevel = getLevel();
                    minExp = getExpPoints();
                break;
                default:
                    pokeTable->load_exp_groups();
                    switch(pokeTable->EXP_GROUPS[newPkmn->getSpeciesIndexNumber()])
                    {
                        case EXP_MED_FAST:
                            minLevel = 0;
                            minExp = 125; 
                        break;
                        case EXP_MED_SLOW:
                            minLevel = 0;
                            minExp = 135;  
                        break;
                        case EXP_FAST:
                            minLevel = 0;
                            minExp = 100;  
                        break;
                        case EXP_SLOW:
                            minLevel = 0;
                            minExp = 156;  
                        break;
                        default:
                            minLevel = 0;
                            minExp = 0;   
                        break;                  
                }
                break;
            }

            if(minExp > newPkmn->getExpPoints())
            {
                newPkmn->setExpPoints(minExp);
            }
            newPkmn->setLevelMet(minLevel);
        }
        return true;

        case VIRTUAL:
        if (getIsHatchable())
        {
            newPkmn->setLevelMet(0);
            return true;
        }
        case FAITHFUL:
        default:
            newPkmn->setLevelMet(getLevel());
        return true;
    }
}

bool GBPokemon::convertGameOfOrigin(Gen3Pokemon *newPkmn, ConversionMethod method)
{
    switch(method)
    {
        case LEGAL:
            newPkmn->setGameOfOrigin(FIRERED);
        return true;

        case FAITHFUL:
        case VIRTUAL:
        default:
            if (generation == 2)
            {
                newPkmn->setGameOfOrigin(HEARTGOLD);
            }
            else
            {
                newPkmn->setGameOfOrigin(FIRERED);
            }
        return true;
    }
}

bool GBPokemon::convertPokeball(Gen3Pokemon *newPkmn)
{
    if (getSpeciesIndexNumber() == MISSINGNO)
    {
        newPkmn->setPokeballCaughtIn(MASTER);
    }
    else
    {
        newPkmn->setPokeballCaughtIn(POKE);
    }

    return true;
}

bool GBPokemon::convertTrainerGender(Gen3Pokemon *newPkmn, ConversionMethod method)
{
    switch(method)
    {
        case VIRTUAL:
            newPkmn->setOriginalTrainerGender(0);
        return true;

        case FAITHFUL:
        case LEGAL:
        default:
            newPkmn->setOriginalTrainerGender(getCaughtDataGender());
        return true;
    }
};

bool GBPokemon::convertAbilityFlag(PokemonTables *pokeTable, Gen3Pokemon *newPkmn)
{
    u32 pid = newPkmn->getPersonalityValue();
    newPkmn->setAbility(pokeTable, pid & 0b1);
    return true;
}

bool GBPokemon::convertRibbonsAndObedience(Gen3Pokemon *newPkmn, ConversionMethod method)
{
    Species speciesIndexNumber = (Species)getSpeciesIndexNumber();
    switch (method)
    {
        case FAITHFUL:
        case LEGAL:
        case VIRTUAL:
           if (speciesIndexNumber == MEW || speciesIndexNumber == LUGIA || speciesIndexNumber == HO_OH || speciesIndexNumber == CELEBI)
            {
                newPkmn->setFatefulEncounterObedience(true);
            }
        return true;

        default:
           if (speciesIndexNumber == MEW || speciesIndexNumber == CELEBI)
            {
                newPkmn->setFatefulEncounterObedience(true);
            }
        return true;
    }
};

bool GBPokemon::setRequestedLetter(Gen3Pokemon *newPkmn)
{
    newPkmn->internalUnownLetter = getUnownLetter();
    return true;
};

bool GBPokemon::setRequestedNature(Gen3Pokemon *newPkmn, ConversionMethod method)
{
    switch(method)
    {
        case FAITHFUL:
            newPkmn->internalNature = NEUTRAL_NATURE;
        return true;

        case LEGAL:
            newPkmn->internalNature = ANY_NATURE;
        return true;

        case VIRTUAL:
        default:
            newPkmn->internalNature = getVirtualConsoleNature();
        return true;
    }
};

bool GBPokemon::setRequestedGender(PokemonTables *pokeTable, Gen3Pokemon *newPkmn)
{
    newPkmn->internalGender = getGender(pokeTable);
    return true;
};

bool GBPokemon::setRequestedAbility(PokemonTables *pokeTable, Gen3Pokemon *newPkmn, ConversionMethod method)
{
    switch(method)
    {
        case VIRTUAL:
            if (pokeTable->get_num_abilities(newPkmn->getSpeciesIndexNumber()) == 1)
            {
                newPkmn->internalAbility = 0;
            } 
            else
            {
                newPkmn->internalAbility = ANY_VALUE;
            }
        return true;

        case FAITHFUL:
        case LEGAL:
        default:
            newPkmn->internalAbility = ANY_VALUE;
        return true;
    }
};

bool GBPokemon::setRequestedSize(Gen3Pokemon *newPkmn, ConversionMethod method)
{
    switch(method)
    {
        case FAITHFUL:
        case LEGAL:
            if (newPkmn->getSpeciesIndexNumber() == MAGIKARP)
            {
                newPkmn->internalSize = ANY_VALUE; // TODO: funny Magikarp conversion
                return true;
            }
        case VIRTUAL:
        default:
            newPkmn->internalSize = ANY_VALUE;
        return true;
    }

};

bool GBPokemon::convertShininess(Gen3Pokemon *newPkmn)
{
    byte nickname[10] = {};
    byte trainerName[7] = {};

    for (int i = 0; i < 10; i++)
    {
        nickname[i] = newPkmn->getNicknameLetter(i);
    }

    for (int i = 0; i < 7; i++)
    {
        trainerName[i] = newPkmn->getOTLetter(i);
    }

    if ((getSpeciesIndexNumber() == 52) &&
        fnv1a_hash(trainerName, 7) == 1342961308 &&
        (fnv1a_hash(nickname, 7) == 1515822901 ||
            fnv1a_hash(nickname, 8) == 2671449886))
    {
        for (int i = 1; i <= 4; i++)
        {
            setDV((Stat)i, 15);
        }
    }

    u16 shinyTest = newPkmn->getTrainerID() ^
                    (newPkmn->getPersonalityValue() >> 0 & 0xFFFF) ^
                    (newPkmn->getPersonalityValue() >> 16 & 0xFFFF);

    if (getIsShiny())
    { // Make shiny
        newPkmn->setSecretID(shinyTest);
    }
    else
    { // Make sure it isn't shiny
        if (shinyTest < 8)
        { // It became shiny, fix that
            newPkmn->setSecretID(51691);
        }
        else
        {
            newPkmn->setSecretID(0);
        }
    }
    return true;
};

const DataVarInfo
    GBPokemon::speciesIndexNumber[2] = {{0x00, 8, 0}, {0x00, 8, 0}},
    GBPokemon::level[2] = {{0x03, 8, 0}, {0x1F, 8, 0}},
    GBPokemon::moveOne[2] = {{0x08, 8, 0}, {0x02, 8, 0}},
    GBPokemon::moveTwo[2] = {{0x09, 8, 0}, {0x03, 8, 0}},
    GBPokemon::moveThree[2] = {{0x0A, 8, 0}, {0x04, 8, 0}},
    GBPokemon::moveFour[2] = {{0x0B, 8, 0}, {0x05, 8, 0}},
    GBPokemon::trainerID[2] = {{0x0C, 16, 0}, {0x06, 16, 0}},
    GBPokemon::expPoints[2] = {{0x0E, 24, 0}, {0x08, 24, 0}},
    GBPokemon::hpStatExp[2] = {{0x11, 16, 0}, {0x0B, 16, 0}},
    GBPokemon::atkStatExp[2] = {{0x13, 16, 0}, {0x0D, 16, 0}},
    GBPokemon::defStatExp[2] = {{0x15, 16, 0}, {0x0F, 16, 0}},
    GBPokemon::speStatExp[2] = {{0x17, 16, 0}, {0x11, 16, 0}},
    GBPokemon::spcStatExp[2] = {{0x19, 16, 0}, {0x13, 16, 0}},
    GBPokemon::atkDV[2] = {{0x1B, 4, 4}, {0x15, 4, 4}},
    GBPokemon::defDV[2] = {{0x1B, 4, 0}, {0x15, 4, 0}},
    GBPokemon::speDV[2] = {{0x1C, 4, 4}, {0x16, 4, 4}},
    GBPokemon::spcDV[2] = {{0x1C, 4, 0}, {0x16, 4, 0}},
    GBPokemon::ppUpNumMoveOne[2] = {{0x1D, 2, 6}, {0x17, 2, 6}},
    GBPokemon::ppNumTotalMoveOne[2] = {{0x1D, 6, 0}, {0x17, 6, 0}},
    GBPokemon::ppUpNumMoveTwo[2] = {{0x1E, 2, 6}, {0x18, 2, 6}},
    GBPokemon::ppNumTotalMoveTwo[2] = {{0x1E, 6, 0}, {0x18, 6, 0}},
    GBPokemon::ppUpNumMoveThree[2] = {{0x1F, 2, 6}, {0x19, 2, 6}},
    GBPokemon::ppNumTotalMoveThree[2] = {{0x1F, 6, 0}, {0x19, 6, 0}},
    GBPokemon::ppUpNumMoveFour[2] = {{0x20, 2, 6}, {0x1A, 2, 6}},
    GBPokemon::ppNumTotalMoveFour[2] = {{0x20, 6, 0}, {0x1A, 6, 0}};

const DataVarInfo *GBPokemon::moves[4] =
    {
        GBPokemon::moveOne,
        GBPokemon::moveTwo,
        GBPokemon::moveThree,
        GBPokemon::moveFour,
},
                  *GBPokemon::statExps[5] =
                      {
                          GBPokemon::hpStatExp,
                          GBPokemon::atkStatExp,
                          GBPokemon::defStatExp,
                          GBPokemon::speStatExp,
                          GBPokemon::spcStatExp,
},
                  *GBPokemon::DVs[5] =
                      {
                          GBPokemon::atkDV, // This is wrong, but it will never
                                            // be accessed anyway.
                          GBPokemon::atkDV,
                          GBPokemon::defDV,
                          GBPokemon::speDV,
                          GBPokemon::spcDV,
},
                  *GBPokemon::PPUpNums[4] =
                      {
                          GBPokemon::ppUpNumMoveOne,
                          GBPokemon::ppUpNumMoveTwo,
                          GBPokemon::ppUpNumMoveThree,
                          GBPokemon::ppUpNumMoveFour,
},
                  *GBPokemon::PPUpTotals[4] = {
                      GBPokemon::ppNumTotalMoveOne,
                      GBPokemon::ppNumTotalMoveTwo,
                      GBPokemon::ppNumTotalMoveThree,
                      GBPokemon::ppNumTotalMoveFour,
};
