#include "config.h" //IWYU pragma: export

const std::string ESC = "\033[";
enum class Tags : unsigned int {
  RESET = 0,
  BOLD = 1,
  FAINT = 2,
  ITALIC = 3,
  UNDERLINE = 4,
  BLINK = 5,
  REVERSE = 7,

  BLACK = 30,
  RED = 31,
  GREEN = 32,
  YELLOW = 33,
  BLUE = 34,
  MAGENTA = 35,
  CYAN = 36,
  WHITE = 37,
  DEFAULT = 39,

  BG_BLACK = 40,
  BG_RED = 41,
  BG_GREEN = 42,
  BG_YELLOW = 43,
  BG_BLUE = 44,
  BG_MAGENTA = 45,
  BG_CYAN = 46,
  BG_WHITE = 47,
  BG_DEFAULT = 49
};

const std::unordered_map<std::string, Tags> keys = {
    {"RESET", Tags::RESET},         {"BOLD", Tags::BOLD},
    {"FAINT", Tags::FAINT},         {"ITALIC", Tags::ITALIC},
    {"UNDERLINE", Tags::UNDERLINE}, {"BLINK", Tags::BLINK},
    {"REVERSE", Tags::REVERSE},

    {"BLACK", Tags::BLACK},         {"RED", Tags::RED},
    {"GREEN", Tags::GREEN},         {"YELLOW", Tags::YELLOW},
    {"BLUE", Tags::BLUE},           {"MAGENTA", Tags::MAGENTA},
    {"CYAN", Tags::CYAN},           {"WHITE", Tags::WHITE},
    {"DEFAULT", Tags::DEFAULT},

    {"BG_BLACK", Tags::BG_BLACK},   {"BG_RED", Tags::BG_RED},
    {"BG_GREEN", Tags::BG_GREEN},   {"BG_YELLOW", Tags::BG_YELLOW},
    {"BG_BLUE", Tags::BG_BLUE},     {"BG_MAGENTA", Tags::BG_MAGENTA},
    {"CYAN_BG", Tags::BG_CYAN},     {"BG_CYAN", Tags::BG_CYAN},
    {"BG_WHITE", Tags::BG_WHITE},   {"BG_DEFAULT", Tags::BG_DEFAULT}};

void printw(const std::string &message) {
  size_t i = 0;

  while (i < message.length()) {
    if (message[i] == '[') {
      size_t close_bracket = message.find(']', i);
      if (close_bracket == std::string::npos) {
        std::cout << message.substr(i);
        break;
      }

      std::string tag = message.substr(i + 1, close_bracket - i - 1);

      if (tag == "/") {
        std::cout << ESC << static_cast<int>(Tags::RESET) << "m";
      } else {
        auto it = keys.find(tag);
        if (it != keys.end()) {
          std::cout << ESC << static_cast<int>(it->second) << "m";
        } else {
          std::cout << message.substr(i, close_bracket - i + 1);
        }
      }

      i = close_bracket + 1;
    } else {
      std::cout << message[i];
      i++;
    }
  }
  std::cout << ESC << static_cast<int>(Tags::RESET) << "m";
}

void println(const std::string &message) {
  printw(message);
  std::cout << std::endl;
}

template <typename T> T read(const std::string &message) {
  T value;
  while (true) {
    printw(message);

    if constexpr (std::is_same_v<T, std::string>) {
      if (std::getline(std::cin, value)) {
        return value;
      }
    } else {
      if (std::cin >> value) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return value;
      }
    }

    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    printw("[BOLD][RED] El valor ingresado no es valido. Reintenta.[/]");
    std::cout << std::endl;
  }
}

int main(int argc, char *argv[]) {
  println("[ITALIC][RED]Hola!");
  return 0;
}
