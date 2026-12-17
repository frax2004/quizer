#include <ModeClassicQuiz.hpp>
#include <Menu.hpp>

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Question, prompt, tags, pool, exclude)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Answer, text, tags)


void client(vector<string_view> args) {

  if(args.empty()) {
    println(stderr, "[Error] missing input data (Q & A).");
    return;
  }

  fs::path input_path = args[0];
  if(not fs::exists(input_path)) {
    println(stderr, "[Error] \"{}\" is not a valid path.", args[0]);
    return;
  }

  if(not fs::is_regular_file(input_path) or input_path.extension() != ".json") {
    println(stderr, "[Error] \"{}\" is not a json file.", args[0]);
    return;
  }

  ifstream input_stream{input_path};
  json content = json::parse(input_stream);

  Quizer quizer = {
    content["questions"].get<vector<Question>>(),
    content["answers"].get<vector<Answer>>()
  };

  InitWindow(1500, 800, "Quizer");
  InitAudioDevice();
  SetTargetFPS(60);

  ARIAL = LoadFont("C:\\Windows\\Fonts\\arial.ttf");
  MENU_BG = LoadTexture(".\\bin\\background.png");
  TITLE = LoadTexture(".\\bin\\title.png");
  MENU_MUSIC = LoadMusicStream(".\\bin\\menu-music.mp3");
  QUIZ_MUSIC = LoadMusicStream(".\\bin\\question-music.mp3");

  unordered_map<State, function<State (Phase, State)>> states = {
    { State::NONE, [](Phase, State) { return State::MENU; } },
    { State::MENU, Menu{} },
    { State::MODE_CLASSIC_QUIZ, ModeClassicQuiz{ quizer } }
  };

  State state = State::MENU;
  State next = state;
  Phase phase = Phase::INITIALIZE;

  while(not WindowShouldClose()) {
    switch(phase) {
      case Phase::INITIALIZE: {
        phase = Phase::UPDATE;
        states[state](Phase::INITIALIZE, state);
        break;
      } case Phase::UPDATE: {
        next = states[state](Phase::UPDATE, state);
        if(next != state) phase = Phase::FINALIZE;
        break;
      } case Phase::FINALIZE: {
        states[state](Phase::FINALIZE, state);
        phase = Phase::INITIALIZE;
        state = next;
        break;
      }
    }
  }

  states[state](Phase::FINALIZE, state);

  UnloadTexture(TITLE);
  UnloadTexture(MENU_BG);
  UnloadMusicStream(MENU_MUSIC);
  UnloadMusicStream(QUIZ_MUSIC);
  UnloadFont(ARIAL);
  CloseAudioDevice();
  CloseWindow();
}

int main(int argc, const char** argv) {
  try {
    client(vector<string_view>(argv+1, argv + argc));
  } catch(exception const& ex) {
    println(stderr, "[Error] an exception occurred: \"{}\"", ex.what());
  }
  return 0;
}