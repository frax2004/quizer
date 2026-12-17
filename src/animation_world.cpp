#include <AnimationWorld.hpp>


auto Animation::begin() -> vector<Keyframe>::iterator {
  return this->keyframes.begin();
}

auto Animation::end() -> vector<Keyframe>::iterator {
  return this->keyframes.end();
}

auto Animation::get_current_keyframe() -> vector<Keyframe>::iterator {
  return next(this->begin(), static_cast<iter_difference_t<vector<Keyframe>::iterator>>(this->current));
}

auto Animation::size() -> size_t {
  return this->keyframes.size();
}

auto Animation::set_current_keyframe(int index) -> void {
  if(this->keyframes.empty()) return;

  if(index < 0) return this->stop();
  if(index >= this->size() and not this->is_looping()) {
    throw out_of_range{ format("Animation::set_current_keyframe(int index = {}) index out of bounds [0, {})", index, this->size()) };
  }
  Keyframe& frame = this->keyframes[this->current = index % this->size()];
  this->val = frame.from;
  this->elapsed = 0;
}

auto Animation::value() -> double {
  return this->val;
}

auto Animation::stop() -> void {
  this->pause();
  this->rewind();
}

auto Animation::rewind() -> void {
  this->set_current_keyframe(0);
}

auto Animation::play() -> void {
  this->running = true;
}

auto Animation::pause() -> void {
  this->running = false;
}

auto Animation::is_playing() const -> bool {
  return this->running;
}

auto Animation::is_looping() const -> bool {
  return this->loop;
}

auto Animation::set_loop_enabled(bool looping) -> void {
  this->loop = looping;
}

auto Animation::step(double dt) -> void {
  if (this->keyframes.empty() || !this->running) return;

  this->elapsed += dt;

  size_t transitions = 0;

  while (this->elapsed >= this->keyframes[this->current].seconds) {
    Keyframe const& frame = this->keyframes[this->current];

    if (this->current + 1 >= this->size() and not this->is_looping()) {
      this->elapsed = frame.seconds;
      this->val = lerp(frame.from, frame.to, frame.function(1.0));
      this->pause();
      return;
    }

    this->elapsed -= frame.seconds;
    this->current = (this->current + 1) % this->size();

    if (++transitions >= this->size()) {
      this->elapsed = fmod(this->elapsed, 1.0);
      break;
    }
  }

  Keyframe const& current_frame = this->keyframes[this->current];
  double t = (current_frame.seconds > 0.0) ? (this->elapsed / current_frame.seconds) : 1.0;

  this->val = std::lerp(
    current_frame.from, 
    current_frame.to, 
    current_frame.function(t)
  );
}

Animation::Animation(vector<Keyframe> keyframes)
  : keyframes { keyframes }
{}

auto AnimationWorld::playAll() -> void {
  ranges::for_each(this->properties | views::values, Animation::play);
}

auto AnimationWorld::step(double dt) -> void {
  for(Animation& animation : this->properties | views::values) {
    if(animation.is_playing()) {
      animation.step(dt);
    }
  }
}

auto AnimationWorld::add(string const& key, Animation&& animation) -> void {
  this->properties.emplace(key, std::forward<Animation>(animation));
}

auto AnimationWorld::get(string const& key) -> Animation& {
  return this->properties.at(key);
}

