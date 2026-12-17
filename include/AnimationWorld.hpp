#pragma once

struct Keyframe {
  double from = 0;
  double to = 0;
  double seconds = 0;
  function<double(double)> function = identity{};
};

struct Animation {
  public:
  vector<Keyframe> keyframes = {};

  public:
  Animation(vector<Keyframe> keyframes = { });

  private:
  int current = 0;
  double elapsed = 0;
  double val = 0;
  bool loop = false;
  bool running = true;

  public:
  auto step(double dt) -> void;
  auto size() -> size_t;
  auto begin() -> vector<Keyframe>::iterator;
  auto end() -> vector<Keyframe>::iterator;
  auto get_current_keyframe() -> vector<Keyframe>::iterator;
  auto set_current_keyframe(int index) -> void;
  auto value() -> double;
  auto rewind() -> void;
  auto play() -> void;
  auto stop() -> void;
  auto pause() -> void;
  auto is_playing() const -> bool;
  auto is_looping() const -> bool;
  auto set_loop_enabled(bool looping) -> void;
};

struct AnimationWorld {
  private:
  unordered_map<string, Animation> properties = {};

  public:
  auto playAll() -> void;
  auto step(double dt) -> void;

  auto add(string const& key, Animation&& animation) -> void;
  auto get(string const& key) -> Animation&;
};