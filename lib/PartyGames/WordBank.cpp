#include "WordBank.h"

namespace party {
namespace words {

namespace {

// Code Spies tiles. Short enough to fit a tile at the UI font size, uppercase so
// the grid reads at arm's length across a table. This list was written for
// e-Minimal and is under the project's MIT licence.
constexpr char kCodeWords[][CODE_WORD_STRIDE] = {
    "ACORN",     "ADVENTURE", "AIRSHIP",  "ALARM",     "ALLEY",     "ALMOND",    "ALPACA",    "AMBER",     "ANKLE",
    "ANTENNA",   "APRON",     "AQUARIUM", "ARCADE",    "ARCH",      "ARMCHAIR",  "ARROW",     "ATTIC",     "AVOCADO",
    "AXE",       "BACKPACK",  "BADGER",   "BALCONY",   "BALLOON",   "BAMBOO",    "BANANA",    "BANJO",     "BARN",
    "BARREL",    "BASKET",    "BATTERY",  "BEAVER",    "BEEHIVE",   "BICYCLE",   "BISCUIT",   "BLANKET",   "BLENDER",
    "BLIZZARD",  "BOOKSHELF", "BOULDER",  "BRACELET",  "BREAD",     "BRICK",     "BROOM",     "BUBBLE",    "BUCKET",
    "BULLDOZER", "BURROW",    "BUTTER",   "BUTTERFLY", "CABIN",     "CACTUS",    "CAMEL",     "CAMERA",    "CAMPFIRE",
    "CANAL",     "CANDLE",    "CANNON",   "CANOE",     "CANYON",    "CARAVAN",   "CARPET",    "CASTLE",    "CEILING",
    "CELLAR",    "CHALK",     "CHAMPION", "CHERRY",    "CHESS",     "CHIMNEY",   "CHIPMUNK",  "CIRCUS",    "CLOCK",
    "CLOUD",     "COCONUT",   "COFFEE",   "COMET",     "COMPASS",   "CORAL",     "CORN",      "COUCH",     "COWBOY",
    "CRAB",      "CRAYON",    "CRYSTAL",  "CUPBOARD",  "CURTAIN",   "CUSHION",   "DAISY",     "DAM",       "DART",
    "DESERT",    "DESK",      "DOLPHIN",  "DOMINO",    "DONKEY",    "DOORBELL",  "DOUGH",     "DRAGONFLY", "DRUM",
    "DUNE",      "DUSTPAN",   "EARRING",  "ECHO",      "ECLIPSE",   "EEL",       "ELBOW",     "ELEVATOR",  "ENVELOPE",
    "ERASER",    "ESCALATOR", "FAIRY",    "FARM",      "FEATHER",   "FERN",      "FERRY",     "FIDDLE",    "FIREFLY",
    "FLAG",      "FLAMINGO",  "FLOOD",    "FLOUR",     "FLOWER",    "FOG",       "FOSSIL",    "FOUNTAIN",  "FOX",
    "FREEZER",   "FROG",      "FROST",    "GALAXY",    "GARAGE",    "GARDEN",    "GARLIC",    "GATE",      "GEYSER",
    "GIRAFFE",   "GLACIER",   "GLOBE",    "GOAT",      "GOBLIN",    "GONDOLA",   "GORILLA",   "GRAPE",     "GRAVY",
    "GUITAR",    "HAMMER",    "HAMMOCK",  "HARBOR",    "HARP",      "HAT",       "HAYSTACK",  "HEDGE",     "HELMET",
    "HERMIT",    "HIGHWAY",   "HILL",     "HIPPO",     "HOCKEY",    "HURRICANE", "IGLOO",     "INK",       "INSECT",
    "ISLAND",    "JACKET",    "JAGUAR",   "JELLY",     "JIGSAW",    "JOURNAL",   "JUGGLER",   "JUNGLE",    "KAYAK",
    "KENNEL",    "KETTLE",    "KITE",     "KITTEN",    "KNOT",      "KOALA",     "LADDER",    "LADYBUG",   "LAGOON",
    "LAKE",      "LAMP",      "LANTERN",  "LAVA",      "LEAF",      "LEMONADE",  "LETTER",    "LIBRARY",   "LIZARD",
    "LLAMA",     "LOBSTER",   "LOCKER",   "LOLLIPOP",  "MAGNET",    "MAILBOX",   "MANGO",     "MAP",       "MARKET",
    "MASK",      "MATTRESS",  "MEADOW",   "MEDAL",     "MELON",     "MERMAID",   "MICROWAVE", "MIRROR",    "MITTEN",
    "MONKEY",    "MOSS",      "MOTH",     "MOTOR",     "MUFFIN",    "MUSEUM",    "MUSHROOM",  "NAPKIN",    "NECKLACE",
    "NEST",      "NOODLE",    "NOTEBOOK", "OAR",       "OASIS",     "OCEAN",     "ONION",     "ORCHARD",   "OSTRICH",
    "OTTER",     "OVEN",      "OWL",      "PADDLE",    "PAINT",     "PALACE",    "PANCAKE",   "PANDA",     "PARROT",
    "PASSPORT",  "PEACH",     "PEANUT",   "PEARL",     "PEBBLE",    "PELICAN",   "PENCIL",    "PEPPER",    "PICNIC",
    "PILLOW",    "PINEAPPLE", "PLANET",   "POCKET",    "POND",      "POPCORN",   "PORCUPINE", "POTATO",    "POTTERY",
    "PRETZEL",   "PUDDLE",    "PUPPET",   "PUZZLE",    "QUILT",     "QUIVER",    "RACCOON",   "RADIO",     "RAFT",
    "RAIN",      "RAINBOW",   "RAKE",     "RECIPE",    "REEF",      "RHINO",     "RIBBON",    "RIVER",     "ROCKET",
    "ROOF",      "ROOSTER",   "RUG",      "SADDLE",    "SAILOR",    "SALAD",     "SALMON",    "SANDAL",    "SANDWICH",
    "SAUCE",     "SAXOPHONE", "SCARF",    "SCISSORS",  "SCOOTER",   "SEAGULL",   "SEESAW",    "SHELF",     "SHELL",
    "SHOVEL",    "SKELETON",  "SLED",     "SLIDE",     "SLIPPER",   "SNAIL",     "SNAKE",     "SOAP",      "SOFA",
    "SOUP",      "SPARROW",   "SPONGE",   "SPOON",     "SQUIRREL",  "STABLE",    "STAIRS",    "STAMP",     "STAPLER",
    "STATUE",    "STEAM",     "STORM",    "STOVE",     "SUBMARINE", "SUGAR",     "SUITCASE",  "SUNFLOWER", "SUNSET",
    "SWAMP",     "SWAN",      "SWEATER",  "TAXI",      "TEAPOT",    "TENT",      "THIMBLE",   "THRONE",    "THUNDER",
    "TICKET",    "TIGER",     "TOAST",    "TOMATO",    "TORNADO",   "TORTOISE",  "TOWEL",     "TRACTOR",   "TREASURE",
    "TRUMPET",   "TULIP",     "TUNNEL",   "TURTLE",    "UMBRELLA",  "VALLEY",    "VASE",      "VELVET",    "VILLAGE",
    "VIOLIN",    "VOLCANO",   "WAGON",    "WAITER",    "WALLET",    "WALNUT",    "WALRUS",    "WARDROBE",  "WATERFALL",
    "WHEEL",     "WHISTLE",   "WIG",      "WINDMILL",  "WINDOW",    "WIZARD",    "WOLF",      "YACHT",     "YAK",
    "YOGURT",    "YOYO",      "ZEBRA",    "ZIPPER",    "ZOO",
};

// Find the Spy word pairs, written for e-Minimal: the civilians share the first word, the undercover gets
// the second. Close enough that a careless clue gives the civilian away.
constexpr char kPairs[][2][PAIR_WORD_STRIDE] = {
    {"Coffee", "Tea"},      {"Ocean", "Lake"},        {"Guitar", "Violin"},  {"Winter", "Autumn"},
    {"Pizza", "Burger"},    {"Doctor", "Nurse"},      {"Train", "Bus"},      {"Candle", "Lamp"},
    {"Butter", "Cheese"},   {"Pencil", "Pen"},        {"Rabbit", "Hare"},    {"Castle", "Palace"},
    {"River", "Canal"},     {"Sugar", "Honey"},       {"Jacket", "Coat"},    {"Cinema", "Theatre"},
    {"Soup", "Stew"},       {"Bicycle", "Scooter"},   {"Mirror", "Window"},  {"Pillow", "Cushion"},
    {"Whisper", "Mumble"},  {"Island", "Peninsula"},  {"Chess", "Checkers"}, {"Cloud", "Fog"},
    {"Comet", "Meteor"},    {"Hotel", "Hostel"},      {"Novel", "Diary"},    {"Statue", "Sculpture"},
    {"Desert", "Savanna"},  {"Piano", "Organ"},       {"Spoon", "Ladle"},    {"Beard", "Moustache"},
    {"Dolphin", "Whale"},   {"Crown", "Tiara"},       {"Ladder", "Stairs"},  {"Blanket", "Duvet"},
    {"Magnet", "Battery"},  {"Puzzle", "Riddle"},     {"Yogurt", "Pudding"}, {"Lawyer", "Judge"},
    {"Harbour", "Airport"}, {"Thunder", "Lightning"}, {"Sofa", "Bench"},     {"Wallet", "Purse"},
    {"Rocket", "Missile"},  {"Bakery", "Cafe"},       {"Tunnel", "Bridge"},  {"Perfume", "Incense"},
    {"Marathon", "Sprint"}, {"Compass", "Map"},
};

}  // namespace

uint16_t codeWordCount() { return sizeof(kCodeWords) / sizeof(kCodeWords[0]); }

const char* codeWord(const uint16_t index) { return kCodeWords[index % codeWordCount()]; }

uint16_t pairCount() { return sizeof(kPairs) / sizeof(kPairs[0]); }

const char* pairCivilian(const uint16_t index) { return kPairs[index % pairCount()][0]; }

const char* pairUndercover(const uint16_t index) { return kPairs[index % pairCount()][1]; }

}  // namespace words
}  // namespace party
