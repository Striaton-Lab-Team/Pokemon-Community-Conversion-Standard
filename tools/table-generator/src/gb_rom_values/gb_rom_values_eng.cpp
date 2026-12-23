#include "gb_rom_values/gb_rom_values.h"

const struct GB_ROM gb_rom_values_eng[] = {
    {// ENG_GREEN, Shin Pokémon Green v1.25.0 (260318)
     .language = ENG_ID,
     .version = GREEN_ID,
     .generation = 1,
     .method = METHOD_NEWLINE,
     .payload_size = 637,
     .box_data_size = 0x462,

     .print_string_start = 0xC456,
     .stack_overwrite_location = 0xDFDD,
     .short_pkmn_name = 0xE3,
     .pointer_pkmn_name = 0xC9,
     .padding_1 = 0,

     .clearScreen = 0x1855,
     .CableClub_TextBoxBorder = 0x5A07,
     .placeString = 0x189B,
     .Serial_ExchangeBytes = 0x21BF,
     ._RemovePokemon = 0x017D68,
     .SaveSAVtoSRAM1 = 0x1C7AC8,
     .SaveSAVtoSRAM2 = 0x1C7AF5,
     .LoadCurrentBoxData = 0,
     .OpenSRAM = 0,
     .SaveBox = 0,
     .Bankswitch = 0x37AF,
     .SoftReset = 0x1EC0,
     .CloseSRAM = 0,
     .garbageDataLocation = 0x19D7,

     .wRemoveMonFromBox = 0xCF95,
     .wCurrentBoxNum = 0xD5A0,
     .wBoxCount = 0xDA80,
     .wWhichPokemon = 0xCF92,
     .wBoxDataStart = 0xDA80,
     .wBoxDataEnd = 0xDEE2,
     .wSerialEnemyDataBlock = 0xD893,
     .wEnemyMonSpecies = 0xCFE5,

     .wSerialEnemyMonsPatchList = 0xC5D0,
     .wSerialOtherGameboyRandomNumberListBlock = 0xCD81,
     .hSerialConnectionStatus = 0xFFAA,

     .transferStringLocation = 0xC444,
     .textBorderUppLeft = 0xC42F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_RED
     .language = ENG_ID,
     .version = RED_ID,
     .generation = 1,
     .method = METHOD_NEWLINE,
     .payload_size = 637,
     .box_data_size = 0x462,

     .print_string_start = 0xC456,
     .stack_overwrite_location = 0xDFDD,
     .short_pkmn_name = 0xE3,
     .pointer_pkmn_name = 0xFC,
     .padding_1 = 0,

     .clearScreen = 0x190F,
     .CableClub_TextBoxBorder = 0x5AB3,
     .placeString = 0x1955,
     .Serial_ExchangeBytes = 0x216F,
     ._RemovePokemon = 0x7B68,
     .SaveSAVtoSRAM1 = 0x1C77E2,
     .SaveSAVtoSRAM2 = 0x1C780F,
     .LoadCurrentBoxData = 0,
     .OpenSRAM = 0,
     .SaveBox = 0,
     .Bankswitch = 0x35D6,
     .SoftReset = 0x1F49,
     .CloseSRAM = 0,
     .garbageDataLocation = 0x0316,

     .wRemoveMonFromBox = 0xCF95,
     .wCurrentBoxNum = 0xD5A0,
     .wBoxCount = 0xDA80,
     .wWhichPokemon = 0xCF92,
     .wBoxDataStart = 0xDA80,
     .wBoxDataEnd = 0xDEE2,
     .wSerialEnemyDataBlock = 0xD893,
     .wEnemyMonSpecies = 0xCFE5,

     .wSerialEnemyMonsPatchList = 0xC5D0,
     .wSerialOtherGameboyRandomNumberListBlock = 0xCD81,
     .hSerialConnectionStatus = 0xFFAA,

     .transferStringLocation = 0xC444,
     .textBorderUppLeft = 0xC42F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_BLUE
     .language = ENG_ID,
     .version = BLUE_ID,
     .generation = 1,
     .method = METHOD_NEWLINE,
     .payload_size = 637,
     .box_data_size = 0x462,

     .print_string_start = 0xC456,
     .stack_overwrite_location = 0xDFDD,
     .short_pkmn_name = 0xE3,
     .pointer_pkmn_name = 0xFC,
     .padding_1 = 0,

     .clearScreen = 0x190F,
     .CableClub_TextBoxBorder = 0x5AB3,
     .placeString = 0x1955,
     .Serial_ExchangeBytes = 0x216F,
     ._RemovePokemon = 0x7B68,
     .SaveSAVtoSRAM1 = 0x1C77E2,
     .SaveSAVtoSRAM2 = 0x1C780F,
     .LoadCurrentBoxData = 0,
     .OpenSRAM = 0,
     .SaveBox = 0,
     .Bankswitch = 0x35D6,
     .SoftReset = 0x1F49,
     .CloseSRAM = 0,
     .garbageDataLocation = 0x0316,

     .wRemoveMonFromBox = 0xCF95,
     .wCurrentBoxNum = 0xD5A0,
     .wBoxCount = 0xDA80,
     .wWhichPokemon = 0xCF92,
     .wBoxDataStart = 0xDA80,
     .wBoxDataEnd = 0xDEE2,
     .wSerialEnemyDataBlock = 0xD893,
     .wEnemyMonSpecies = 0xCFE5,

     .wSerialEnemyMonsPatchList = 0xC5D0,
     .wSerialOtherGameboyRandomNumberListBlock = 0xCD81,
     .hSerialConnectionStatus = 0xFFAA,

     .transferStringLocation = 0xC444,
     .textBorderUppLeft = 0xC42F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_YELLOW
     .language = ENG_ID,
     .version = YELLOW_ID,
     .generation = 1,
     .method = METHOD_MEW,
     .payload_size = 637,
     .box_data_size = 0x462,

     .print_string_start = 0xC456,
     .stack_overwrite_location = 0xDFDD,
     .short_pkmn_name = 0x15,
     .pointer_pkmn_name = 0xE3,
     .padding_1 = 0,

     .clearScreen = 0x16DD,
     .CableClub_TextBoxBorder = 0x16F0, // TextBoxBoarder, since the Cable Club isn't loaded
     .placeString = 0x1723,
     .Serial_ExchangeBytes = 0x1FCB,
     ._RemovePokemon = 0x017A0F,
     .SaveSAVtoSRAM1 = 0x1C7B32,
     .SaveSAVtoSRAM2 = 0x1C7B56,
     .LoadCurrentBoxData = 0x1C79FC,
     .OpenSRAM = 0x3E99,
     .SaveBox = 0,
     .Bankswitch = 0x3E84,
     .SoftReset = 0x1D05,
     .CloseSRAM = 0x3EA9,
     .garbageDataLocation = 0x0161,

     .wRemoveMonFromBox = 0xCF94,
     .wCurrentBoxNum = 0xD59F,
     .wBoxCount = 0xDA7F,
     .wWhichPokemon = 0xCF91,
     .wBoxDataStart = 0xDA7F,
     .wBoxDataEnd = 0xDEE1,
     .wSerialEnemyDataBlock = 0xD892,
     .wEnemyMonSpecies = 0xCFE4,

     .wSerialEnemyMonsPatchList = 0xC5D0,
     .wSerialOtherGameboyRandomNumberListBlock = 0xCD81,
     .hSerialConnectionStatus = 0xFFAA,

     .transferStringLocation = 0xC444,
     .textBorderUppLeft = 0xC42F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_GOLD
     .language = ENG_ID,
     .version = GOLD_ID,
     .generation = 2,
     .method = METHOD_GEN2,
     .payload_size = 672,
     .box_data_size = 0x44E,

     .print_string_start = 0xC442,
     .stack_overwrite_location = 0xDFCB, // Found by seeing where 772C is stored in the stack, 772C is the code that calls PlaceString
     .short_pkmn_name = 0x4E,
     .pointer_pkmn_name = 0,
     .padding_1 = 0,

     .clearScreen = 0x000EE2,
     .CableClub_TextBoxBorder = 0x0A4D88, // LinkTextboxAtHL
     .placeString = 0x000F74,
     .Serial_ExchangeBytes = 0x0710,
     ._RemovePokemon = 0x03603F, // RemoveMonFromPartyOrBox
     .SaveSAVtoSRAM1 = 0,
     .SaveSAVtoSRAM2 = 0,
     .LoadCurrentBoxData = 0,
     .OpenSRAM = 0x0030E1,
     .SaveBox = 0x054DF6,
     .Bankswitch = 0,
     .SoftReset = 0x05B0,
     .CloseSRAM = 0,
     .garbageDataLocation = 0x0654,

     .wRemoveMonFromBox = 0x01D008,   // wPokemonWithdrawDepositParameter
     .wCurrentBoxNum = 0x01D8BC,      // wCurBox
     .wBoxCount = 0x01AD6C,           // sBoxCount
     .wWhichPokemon = 0x01D005,       // wCurPartyMon
     .wBoxDataStart = 0x01AD6C,         // sBoxStart
     .wBoxDataEnd = 0x01B1BA,           // sBoxEnd
     .wSerialEnemyDataBlock = 0x01DD40, // wOTPartyData
     .wEnemyMonSpecies = 0x01D0EF,

     .wSerialEnemyMonsPatchList = 0xC5D0,                // wOTPatchLists
     .wSerialOtherGameboyRandomNumberListBlock = 0xD0EF, // wOTLinkBattleRNData
     .hSerialConnectionStatus = 0xFFCD,

     .transferStringLocation = 0xC444,
     .textBorderUppLeft = 0xC42F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_SILVER
     .language = ENG_ID,
     .version = SILVER_ID,
     .generation = 2,
     .method = METHOD_GEN2,
     .payload_size = 672,
     .box_data_size = 0x44E,

     .print_string_start = 0xC442,
     .stack_overwrite_location = 0xDFCB, // Found by seeing where 772C is stored in the stack, 772C is the code that calls PlaceString
     .short_pkmn_name = 0x4E,
     .pointer_pkmn_name = 0,
     .padding_1 = 0,

     .clearScreen = 0x000EE2,
     .CableClub_TextBoxBorder = 0x0A4D88, // LinkTextboxAtHL
     .placeString = 0x000F74,
     .Serial_ExchangeBytes = 0x0710,
     ._RemovePokemon = 0x03603D, // RemoveMonFromPartyOrBox
     .SaveSAVtoSRAM1 = 0,
     .SaveSAVtoSRAM2 = 0,
     .LoadCurrentBoxData = 0,
     .OpenSRAM = 0x0030E1,
     .SaveBox = 0x054DF6,
     .Bankswitch = 0,
     .SoftReset = 0x05B0,
     .CloseSRAM = 0,
     .garbageDataLocation = 0x0654,

     .wRemoveMonFromBox = 0x01D008,   // wPokemonWithdrawDepositParameter
     .wCurrentBoxNum = 0x01D8BC,      // wCurBox
     .wBoxCount = 0x01AD6C,           // sBoxCount
     .wWhichPokemon = 0x01D005,       // wCurPartyMon
     .wBoxDataStart = 0x01AD6C,         // sBoxStart
     .wBoxDataEnd = 0x01B1BA,           // sBoxEnd
     .wSerialEnemyDataBlock = 0x01DD40, // wOTPartyData
     .wEnemyMonSpecies = 0x01D0EF,

     .wSerialEnemyMonsPatchList = 0xC5D0,                // wOTPatchLists
     .wSerialOtherGameboyRandomNumberListBlock = 0xD0EF, // wOTLinkBattleRNData
     .hSerialConnectionStatus = 0xFFCD,

     .transferStringLocation = 0xC444,
     .textBorderUppLeft = 0xC42F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_CRYSTAL
     .language = ENG_ID,
     .version = CRYSTAL_ID,
     .generation = 2,
     .method = METHOD_GEN2,
     .payload_size = 672,
     .box_data_size = 0x44E,

     .print_string_start = 0xC544,
     .stack_overwrite_location = 0xE0BB, // Found by seeing where 7622 is stored in the stack, 7622 is the code that calls PlaceString (PlaceTradePartnerNamesAndParty)
     .short_pkmn_name = 0x4E,
     .pointer_pkmn_name = 0,
     .padding_1 = 0,

     .clearScreen = 0x000FDB,
     .CableClub_TextBoxBorder = 0x0A4EEF, // LinkTextboxAtHL
     .placeString = 0x001078,
     .Serial_ExchangeBytes = 0x075F,
     ._RemovePokemon = 0x036039, // RemoveMonFromPartyOrBox
     .SaveSAVtoSRAM1 = 0,
     .SaveSAVtoSRAM2 = 0,
     .LoadCurrentBoxData = 0,
     .OpenSRAM = 0x002FCB,
     .SaveBox = 0x054E0C,
     .Bankswitch = 0,
     .SoftReset = 0x0150, // Reset
     .CloseSRAM = 0,
     .garbageDataLocation = 0x0770,

     .wRemoveMonFromBox = 0x01D10B,   // wPokemonWithdrawDepositParameter
     .wCurrentBoxNum = 0x01DB72,      // wCurBox
     .wBoxCount = 0x01AD10,           // sBoxCount
     .wWhichPokemon = 0x01D109,       // wCurPartyMon
     .wBoxDataStart = 0x01AD10,       // sBox
     .wBoxDataEnd = 0x01B15E,         // sBoxEnd
     .wSerialEnemyDataBlock = 0x01D26B, // wOTPartyData
     .wEnemyMonSpecies = 0x01D206,

     .wSerialEnemyMonsPatchList = 0xC6D0,                // wOTPatchLists
     .wSerialOtherGameboyRandomNumberListBlock = 0xD206, // wOTLinkBattleRNData
     .hSerialConnectionStatus = 0xFFCB,

     .transferStringLocation = 0xC544,
     .textBorderUppLeft = 0xC52F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_YELLOW_LEGACY, v1.0.10
     .language = ENG_ID,
     .version = YELLOW_LEGACY_ID,
     .generation = 1,
     .method = METHOD_MEW,
     .payload_size = 637,
     .box_data_size = 0x462,

     .print_string_start = 0xC456,
     .stack_overwrite_location = 0xDFDD,
     .short_pkmn_name = 0x15,
     .pointer_pkmn_name = 0xE3,
     .padding_1 = 0,

     .clearScreen = 0x16E9,
     .CableClub_TextBoxBorder = 0x16FC, // TextBoxBorder
     .placeString = 0x172F,
     .Serial_ExchangeBytes = 0x1F6C,
     ._RemovePokemon = 0x017C33,
     .SaveSAVtoSRAM1 = 0x1C7AA7,
     .SaveSAVtoSRAM2 = 0x1C7ACB,
     .LoadCurrentBoxData = 0x1C7990, // LoadSAV1
     .OpenSRAM = 0x3E9C,             // SwitchSRAMBankAndLatchClockData
     .SaveBox = 0,
     .Bankswitch = 0x3E87,
     .SoftReset = 0x1CA6,
     .CloseSRAM = 0x3EAC, // PrepareRTCDataAndDisableSRAM
     .garbageDataLocation = 0x0161,

     .wRemoveMonFromBox = 0xCF94,
     .wCurrentBoxNum = 0xD5ED,
     .wBoxCount = 0xDA7F,
     .wWhichPokemon = 0xCF91,
     .wBoxDataStart = 0xDA7F,
     .wBoxDataEnd = 0xDEE1,
     .wSerialEnemyDataBlock = 0xD892,
     .wEnemyMonSpecies = 0xCFE4,

     .wSerialEnemyMonsPatchList = 0xC5D0,
     .wSerialOtherGameboyRandomNumberListBlock = 0xCD81,
     .hSerialConnectionStatus = 0xFFAA,

     .transferStringLocation = 0xC444,
     .textBorderUppLeft = 0xC42F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_CRYSTAL_LEGACY, v1.3.1
     .language = ENG_ID,
     .version = CRYSTAL_LEGACY_ID,
     .generation = 2,
     .method = METHOD_GEN2,
     .payload_size = 672,
     .box_data_size = 0x44E,

     .print_string_start = 0xC544,
     .stack_overwrite_location = 0xE0BB, // Found by seeing where 7B6C is stored in the stack, 7B6C is the code that calls PlaceString (PlaceTradePartnerNamesAndParty)
     .short_pkmn_name = 0x4E,
     .pointer_pkmn_name = 0,
     .padding_1 = 0,

     .clearScreen = 0x000FDB,
     .CableClub_TextBoxBorder = 0x0A4EEF, // LinkTextboxAtHL
     .placeString = 0x001078,
     .Serial_ExchangeBytes = 0x075F,
     ._RemovePokemon = 0x03608C, // RemoveMonFromPartyOrBox
     .SaveSAVtoSRAM1 = 0,
     .SaveSAVtoSRAM2 = 0,
     .LoadCurrentBoxData = 0,
     .OpenSRAM = 0x002F94,
     .SaveBox = 0x054C70,
     .Bankswitch = 0,
     .SoftReset = 0x0150, // Reset
     .CloseSRAM = 0,
     .garbageDataLocation = 0x0770,

     .wRemoveMonFromBox = 0x01D116,   // wPokemonWithdrawDepositParameter
     .wCurrentBoxNum = 0x01DB7D,      // wCurBox
     .wBoxCount = 0x01AD10,           // sBoxCount
     .wWhichPokemon = 0x01D114,       // wCurPartyMon
     .wBoxDataStart = 0x01AD10,       // sBox
     .wBoxDataEnd = 0x01B15E,         // sBoxEnd
     .wSerialEnemyDataBlock = 0x01D276, // wOTPartyData
     .wEnemyMonSpecies = 0x01D211,

     .wSerialEnemyMonsPatchList = 0xC6D0,                // wOTPatchLists
     .wSerialOtherGameboyRandomNumberListBlock = 0xD211, // wOTLinkBattleRNData
     .hSerialConnectionStatus = 0xFFCB,

     .transferStringLocation = 0xC544,
     .textBorderUppLeft = 0xC52F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_PURERED, PureRGB v2.7.8
     .language = ENG_ID,
     .version = PURERED_ID,
     .generation = 1,
     .method = METHOD_MEW,
     .payload_size = 637,
     .box_data_size = 0x462,

     .print_string_start = 0xC456,
     .stack_overwrite_location = 0xDFDD,
     .short_pkmn_name = 0x15,
     .pointer_pkmn_name = 0xD1,
     .padding_1 = 0,

     .clearScreen = 0x16C7,
     .CableClub_TextBoxBorder = 0x57E8,
     .placeString = 0x182B,
     .Serial_ExchangeBytes = 0x20E4,
     ._RemovePokemon = 0x0177E6,
     .SaveSAVtoSRAM1 = 0x1C785C, // SaveCurrentBoxData
     .SaveSAVtoSRAM2 = 0x1C7887, // SavePartyAndDexData
     .LoadCurrentBoxData = 0x1C7740,
     .OpenSRAM = 0,
     .SaveBox = 0,
     .Bankswitch = 0x3417,
     .SoftReset = 0x1E04,
     .CloseSRAM = 0,
     .garbageDataLocation = 0x0301,

     .wRemoveMonFromBox = 0xCF95,
     .wCurrentBoxNum = 0xD5A8,
     .wBoxCount = 0xDA88,
     .wWhichPokemon = 0xCF92,
     .wBoxDataStart = 0xDA88,
     .wBoxDataEnd = 0xDEEA,
     .wSerialEnemyDataBlock = 0xD89B,
     .wEnemyMonSpecies = 0xCFE3,

     .wSerialEnemyMonsPatchList = 0xC5D0,
     .wSerialOtherGameboyRandomNumberListBlock = 0xCD81,
     .hSerialConnectionStatus = 0xFFAA,

     .transferStringLocation = 0xC444,
     .textBorderUppLeft = 0xC42F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_PUREBLUE, PureRGB v2.7.8
     .language = ENG_ID,
     .version = PUREBLUE_ID,
     .generation = 1,
     .method = METHOD_MEW,
     .payload_size = 637,
     .box_data_size = 0x462,

     .print_string_start = 0xC456,
     .stack_overwrite_location = 0xDFDD,
     .short_pkmn_name = 0x15,
     .pointer_pkmn_name = 0xD1,
     .padding_1 = 0,

     .clearScreen = 0x16C7,
     .CableClub_TextBoxBorder = 0x57E8,
     .placeString = 0x182B,
     .Serial_ExchangeBytes = 0x20E4,
     ._RemovePokemon = 0x0177E7,
     .SaveSAVtoSRAM1 = 0x1C785C, // SaveCurrentBoxData
     .SaveSAVtoSRAM2 = 0x1C7887, // SavePartyAndDexData
     .LoadCurrentBoxData = 0x1C7740,
     .OpenSRAM = 0,
     .SaveBox = 0,
     .Bankswitch = 0x3417,
     .SoftReset = 0x1E04,
     .CloseSRAM = 0,
     .garbageDataLocation = 0x0301,

     .wRemoveMonFromBox = 0xCF95,
     .wCurrentBoxNum = 0xD5A8,
     .wBoxCount = 0xDA88,
     .wWhichPokemon = 0xCF92,
     .wBoxDataStart = 0xDA88,
     .wBoxDataEnd = 0xDEEA,
     .wSerialEnemyDataBlock = 0xD89B,
     .wEnemyMonSpecies = 0xCFE3,

     .wSerialEnemyMonsPatchList = 0xC5D0,
     .wSerialOtherGameboyRandomNumberListBlock = 0xCD81,
     .hSerialConnectionStatus = 0xFFAA,

     .transferStringLocation = 0xC444,
     .textBorderUppLeft = 0xC42F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0},
    {// ENG_PUREGREEN, PureRGB v2.7.8
     .language = ENG_ID,
     .version = PUREGREEN_ID,
     .generation = 1,
     .method = METHOD_MEW,
     .payload_size = 637,
     .box_data_size = 0x462,

     .print_string_start = 0xC456,
     .stack_overwrite_location = 0xDFDD,
     .short_pkmn_name = 0x15,
     .pointer_pkmn_name = 0xD1,
     .padding_1 = 0,

     .clearScreen = 0x16C7,
     .CableClub_TextBoxBorder = 0x57E8,
     .placeString = 0x182B,
     .Serial_ExchangeBytes = 0x20E4,
     ._RemovePokemon = 0x0177EC,
     .SaveSAVtoSRAM1 = 0x1C785C, // SaveCurrentBoxData
     .SaveSAVtoSRAM2 = 0x1C7887, // SavePartyAndDexData
     .LoadCurrentBoxData = 0x1C7740,
     .OpenSRAM = 0,
     .SaveBox = 0,
     .Bankswitch = 0x3417,
     .SoftReset = 0x1E04,
     .CloseSRAM = 0,
     .garbageDataLocation = 0x0301,

     .wRemoveMonFromBox = 0xCF95,
     .wCurrentBoxNum = 0xD5A8,
     .wBoxCount = 0xDA88,
     .wWhichPokemon = 0xCF92,
     .wBoxDataStart = 0xDA88,
     .wBoxDataEnd = 0xDEEA,
     .wSerialEnemyDataBlock = 0xD89B,
     .wEnemyMonSpecies = 0xCFE3,

     .wSerialEnemyMonsPatchList = 0xC5D0,
     .wSerialOtherGameboyRandomNumberListBlock = 0xCD81,
     .hSerialConnectionStatus = 0xFFAA,

     .transferStringLocation = 0xC444,
     .textBorderUppLeft = 0xC42F,
     .textBorderWidth = 12,
     .textBorderHeight = 1,
     .padding_2 = 0}};

const u16 gb_rom_values_eng_size = static_cast<u16>(sizeof(gb_rom_values_eng) / sizeof(struct GB_ROM));