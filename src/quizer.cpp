#include <Random.hpp>
#include <Quizer.hpp>


Quiz::Quiz(string question, vector<string> truthy, vector<string> falsy) 
  : question { question }
{
  this->answers.assign_range(
    views::concat(
      views::zip(views::repeat(true, truthy.size()), truthy),
      views::zip(views::repeat(false, falsy.size()), falsy)
    )
  );

  ranges::shuffle(this->answers, mt19937{random_device{}()});
}

auto Quiz::toString() -> string {
  return format("{}\n{:s}", this->question, this->answers | views::values | views::join_with("\n"s));
}

Quizer::Quizer(vector<Question> questions, vector<Answer> answers)
  : questions { questions }
{
  this->tags = answers 
  | views::transform(&Answer::tags) 
  | views::join 
  | ranges::to<set>()
  ;

  for(Answer& answer : answers) {
    for(string& tag : answer.tags) {
      this->answers_by_tag[tag].insert(answer.text);
    }
  }
}

template<class T>
auto operator-(set<T> const& lhs, set<T> const& rhs) -> set<T> {
  set<T> result { };
  ranges::set_difference(lhs, rhs, inserter(result, result.end()));
  return result;
}

auto Quizer::random_quiz() const -> Quiz {
  Question question = random::choose(this->questions);
  set<string> const& pool_answers = this->answers_by_tag.at(question.pool);

  if(not question.tags.empty()) {
    string correct_tag = random::choose(question.tags);
    set<string> excluded_extra = question.exclude
    | views::transform([this](string const& tag) { return this->answers_by_tag.at(tag); })
    | views::join
    | ranges::to<set<string>>()
    ;

    set<string> correct = this->answers_by_tag.at(correct_tag) - excluded_extra;
    set<string> valid = question.tags
    | views::transform([this](string const& tag) { return this->answers_by_tag.at(tag); })
    | views::join
    | ranges::to<set<string>>()
    ;
    set<string> incorrect = pool_answers - valid - excluded_extra;

    mt19937 rd {random_device{}()};
    vector<string> false_answers = { };

    if(incorrect.size() >= 2 and rd()/(double)rd.max() < .15) {
      false_answers = views::concat(
        views::single("tutte"s), 
        random::sample(incorrect, 2)
      )
      | ranges::to<vector<string>>();
    } else false_answers = random::sample(
      incorrect,
      min(3ULL, incorrect.size())
    );

    return Quiz {
      question.prompt,
      random::sample(correct, 1),
      false_answers
    };
  } else return Quiz {
    question.prompt,
    vector<string>{"tutte"s},
    random::sample(pool_answers, min(3ULL, pool_answers.size()))
  };
}