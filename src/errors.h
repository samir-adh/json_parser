#include <exception>
#include <string>

class NotImplemetedError : std::exception {
public:
  std::string msg{"This has not been implemented yet."};
  NotImplemetedError() {};
  NotImplemetedError(std::string cause) { msg += "Cause: " + cause; };
  const char *what() const noexcept { return msg.c_str(); };
};
