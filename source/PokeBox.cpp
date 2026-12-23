#include "PokeBox.h"
#include <string>

#if ON_GBA
#include "global_frame_controller.h"
#include "text_engine.h"
#include "ptgb_save_data_manager.h"
#endif

PokeBox::PokeBox()
    : boxStorage()
    , nullMon(new Pokemon())
    , currIndex(0)
    , stabilize_mythical(false)
{
}

bool PokeBox::addPokemon(Pokemon *currPkmn)
{
    if (currIndex < 30)
    {
        boxStorage[currIndex] = currPkmn;
        currIndex++;
        return true;
    }
    return false;
}

Pokemon *PokeBox::getPokemon(int index)
{
    if (index < currIndex)
    {
        return boxStorage[index];
    }
    return nullMon;
}

GBPokemon *PokeBox::getGBPokemon(int index)
{
    Pokemon *currPkmn = getPokemon(index);
    GBPokemon *currGBPkmn = (GBPokemon *)currPkmn;
    return currGBPkmn;
}

Gen3Pokemon *PokeBox::getGen3Pokemon(int index)
{
    Pokemon *currPkmn = getPokemon(index);
    if (currPkmn == nullMon)
    {
        return (Gen3Pokemon *)nullMon;
    }
    Gen3Pokemon *currGen3Pkmn = (Gen3Pokemon *)currPkmn;
    currGen3Pkmn->updateSecurityData();
    return currGen3Pkmn;
}

bool PokeBox::removePokemon(int index)
{
    if (index < currIndex)
    {
        delete boxStorage[index];
        for (int i = index; i < (currIndex - 1); i++)
        {
            boxStorage[i] = boxStorage[i + 1];
        }
        currIndex -= 1;
        return true;
    }
    return false;
}

void PokeBox::reset()
{
    for (int i = 0; i < currIndex; i++)
    {
        delete boxStorage[i];
        boxStorage[i] = nullptr;
    }
    currIndex = 0;
}

// This used to load our data in from an array
void PokeBox::loadData(int generation, Language nLang, const byte nDataArray[])
{
    int pkmnCount = nDataArray[0];
    int maxPkmn = (nLang == JAPANESE) ? 30 : 20;

    if (pkmnCount > maxPkmn)
    {
        pkmnCount = maxPkmn;
    }
    for (int pkmnIndex = 0; pkmnIndex < pkmnCount; pkmnIndex++)
    {
        GBPokemon *newPkmn = nullptr;
        if (generation == 1)
        {
            newPkmn = new Gen1Pokemon(nLang);
        }
        else if (generation == 2)
        {
            newPkmn = new Gen2Pokemon(nLang);
        }

        int externalIDOffset = 1;
        int dataOffset = externalIDOffset + (maxPkmn * 1) + 1;
        int trainerNameOffset = dataOffset + (maxPkmn * newPkmn->dataArraySize);
        int nicknameOffset = trainerNameOffset + (maxPkmn * newPkmn->OTArraySize);

        externalIDOffset += pkmnIndex * 1;
        dataOffset += pkmnIndex * newPkmn->dataArraySize;
        trainerNameOffset += pkmnIndex * newPkmn->OTArraySize;
        nicknameOffset += pkmnIndex * newPkmn->nicknameArraySize;

        newPkmn->loadData(nLang,
            &nDataArray[dataOffset],        // Pokemon Data
            &nDataArray[nicknameOffset],    // Nickname
            &nDataArray[trainerNameOffset], // Trainer Name
            nDataArray[externalIDOffset]    // External ID Number
        );

        addPokemon(newPkmn);
    }
}

void PokeBox::convertPkmn(PokemonTables *table, int index)
{
    Gen3Pokemon *convertedPkmn = new Gen3Pokemon();
    Pokemon *basePkmn = getPokemon(index);
    GBPokemon *oldPkmn = (GBPokemon *)(basePkmn);

    oldPkmn->convertToGen3(table, convertedPkmn, LEGAL, stabilize_mythical);

    // Set the initial checksum so that isEncrypted() correctly returns false
    // for this freshly converted, unencrypted Pokemon.
    convertedPkmn->setChecksum(convertedPkmn->calculateChecksum());

    delete getPokemon(index);
    boxStorage[index] = convertedPkmn;
}

void PokeBox::convertAll(PokemonTables *table)
{
    for (int i = 0; i < currIndex; i++)
    {
        convertPkmn(table, i);
    }
}

int PokeBox::getNumInBox() { return currIndex; }

int PokeBox::getNumValid()
{
    int numValid = 0;
    for (int i = 0; i < currIndex; i++)
    {
        if (getPokemon(i)->isValid)
        {
            numValid++;
        }
    }
    return numValid;
}

bool PokeBox::getContainsMythical()
{
    bool out = false;
    for (int i = 0; i < getNumInBox(); i++)
    {
        out |= (getPokemon(i)->getSpeciesIndexNumber() == MEW || getPokemon(i)->getSpeciesIndexNumber() == CELEBI);
    }
    return out;
}

bool PokeBox::getContainsInvalid()
{
	bool out = false;
	for (int i = 0; i < getNumInBox(); i++)
	{

		out |= !getGBPokemon(i)->isValid;
	}
	return out;
}

bool PokeBox::getContainsMissingNo()
{
	bool out = false;
	for (int i = 0; i < getNumInBox(); i++)
	{

		out |= getPokemon(i)->isValid &&
        getPokemon(i)->getSpeciesIndexNumber() == MISSINGNO;
	}
	return out;
}

#if ON_GBA

bool PokeBox::getHasNewPkmn() // If Pokemon is not in the dex
{
    bool out = false;
    for (int i = 0; i < getNumInBox(); i++)
    {
        out |= !is_caught(getPokemon(i)->getSpeciesIndexNumber());
    }
    return out;
}

#else
std::string PokeBox::printDataArray()
{
    std::stringstream ss;
    for (int i = 0; i < currIndex; i++)
    {
        if (boxStorage[i]->generation == 3)
        {
            ss << ((Gen3Pokemon *)boxStorage[i])->printDataArray(true) << "\n";
        }
    }
    return ss.str();
}

void PokeBox::print(PokemonTables *pokeTable, std::ostream &os)
{
    for (int i = 0; i < currIndex; i++)
    {
        os << "\n"
           << "---------------- " << "POKEMON #" << i << " ----------------" << "\n";
        boxStorage[i]->print(pokeTable, os);
        os << "\n";
    }
}

#endif