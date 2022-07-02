#ifndef SRC_TOKENIZER_TOKENIZER_H_
#define SRC_TOKENIZER_TOKENIZER_H_

#include <string>
#include <vector>

namespace tokenizer {
class Tokenizer {
 private:
  std::string code_str;
  std::vector<std::string> token_vector;

 public:
  explicit Tokenizer(std::string code_str = "");
  bool consume(std::string op);
};
}  // namespace tokenizer

#endif  // SRC_TOKENIZER_TOKENIZER_H_
