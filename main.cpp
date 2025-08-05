#include <chrono>
#include <iostream>
#include <memory>
// #include <unordered_map>
#include <map>
#include <vector>

constexpr int sizeMap = 50;
constexpr int numberOfIter = 5760;

using namespace std;
class Derivatives {
 public:
  void reset();

  void addValue(int numVar, double value);

  void init();

 private:
  std::vector<double> values_;
  std::vector<int> indices_;
};

class DerivativesMap {
  public:
  void reset();

  void addValue(int numVar, double value);

  private:
    std::map<int, double> values_;
};

typedef enum {
 IR_DERIVATIVE = 0,
 II_DERIVATIVE = 1
} typeDerivative_t;

class BusDerivativesMap {
  public:
  void reset();

  void addDerivative(typeDerivative_t type, int numVar, double value);

  private:
  DerivativesMap irDerivatives_;
  DerivativesMap iiDerivatives_;
};

class BusDerivatives {
  public:
  void reset();

  void addDerivative(typeDerivative_t type, int numVar, double value);

  void init();

  private:
    Derivatives irDerivatives_;
    Derivatives iiDerivatives_;
};

class Bus {
  public:
    Bus() = default;
    void initDerivatives();
    void evalDerivatives();
    void init();
 private:
   std::shared_ptr<BusDerivatives> derivatives_;
};

class BusMap {
  public:
  BusMap() = default;
  void initDerivatives();
  void init();
  void evalDerivatives();
  private:
  std::shared_ptr<BusDerivativesMap> derivatives_;
};

void
Derivatives::reset() {
  for (int i = 0 ; i < values_.size() ; ++i) {
    values_[i] = 0.;
  }
}

void
DerivativesMap::reset() {
  // for (auto& value : values_) {
  //   value.second = 0.;
  // }
  values_.clear();
}

void
Derivatives::addValue(const int numVar, const double value) {
  auto it = std::find(indices_.begin(), indices_.end(), numVar);
  if (it == indices_.end()) {
    indices_.push_back(numVar);
    values_.push_back(value);
  } else {
    int index = it - indices_.begin();
    values_[index] += value;
  }
}

void
DerivativesMap::addValue(const int numVar, const double value) {
  values_[numVar] += value;
}

void
Derivatives::init() {
  values_.reserve(sizeMap);
  indices_.reserve(sizeMap);
}

void
BusDerivatives::reset() {
  irDerivatives_.reset();
  iiDerivatives_.reset();
}

void
BusDerivativesMap::reset() {
  irDerivatives_.reset();
  iiDerivatives_.reset();
}

void
BusDerivativesMap::addDerivative(typeDerivative_t type, const int numVar, const double value) {
  switch (type) {
    case IR_DERIVATIVE:
      irDerivatives_.addValue(numVar, value);
    break;
    case II_DERIVATIVE:
      iiDerivatives_.addValue(numVar, value);
    break;
    default:
      throw;
  }
}

void
BusDerivatives::addDerivative(typeDerivative_t type, const int numVar, const double value) {
  switch (type) {
    case IR_DERIVATIVE:
      irDerivatives_.addValue(numVar, value);
    break;
    case II_DERIVATIVE:
      iiDerivatives_.addValue(numVar, value);
    break;
    default:
      throw;
  }
}

void
BusDerivatives::init() {
  irDerivatives_.init();
  iiDerivatives_.init();
}

void
Bus::initDerivatives() {
  derivatives_->reset();
}

void
BusMap::initDerivatives() {
  derivatives_->reset();
}

void
Bus::init() {
  derivatives_ = std::make_shared<BusDerivatives>();
  derivatives_->init();
  for (int i = 0 ; i < sizeMap ; ++i) {
    derivatives_->addDerivative(IR_DERIVATIVE, i, -1);
    derivatives_->addDerivative(II_DERIVATIVE, i, -1);
  }
}

void
BusMap::init() {
  derivatives_ = std::make_shared<BusDerivativesMap>();
  for (int i = 0 ; i < sizeMap ; ++i) {
    derivatives_->addDerivative(IR_DERIVATIVE, i, -1);
    derivatives_->addDerivative(II_DERIVATIVE, i, -1);
  }
}

void
Bus::evalDerivatives() {
  for (int i = 0 ; i < sizeMap ; ++i) {
    derivatives_->addDerivative(IR_DERIVATIVE, i, -1);
    derivatives_->addDerivative(II_DERIVATIVE, i, -1);
  }
}

void
BusMap::evalDerivatives() {
  for (int i = 0 ; i < sizeMap ; ++i) {
    derivatives_->addDerivative(IR_DERIVATIVE, i, -1);
    derivatives_->addDerivative(II_DERIVATIVE, i, -1);
  }
}

int main() {
  int numberOfBus = 2051;

  std::vector<shared_ptr<Bus>> buses;
  for (int i = 0; i < numberOfBus; ++i) {
    buses.push_back(std::make_shared<Bus>());
  }

  std::vector<shared_ptr<BusMap>> busesMap;
  for (int i = 0; i < numberOfBus; ++i) {
    busesMap.push_back(std::make_shared<BusMap>());
  }

  for (auto& bus : buses)
    bus->init();

  for (auto& bus : busesMap)
    bus->init();

  std::chrono::steady_clock::time_point startPoint = std::chrono::steady_clock::now();


  for (int i = 0 ; i < numberOfIter; ++i) {
    for (auto& bus : buses) {
      bus->initDerivatives();
    }
    for (auto& bus : buses) {
      bus->evalDerivatives();
    }
  }

  auto duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - startPoint);
  double elapsedTime = (duration.count()) / 1000000;

  std::cout << "elapsedTime " << elapsedTime << std::endl;

  startPoint = std::chrono::steady_clock::now();

  for (int i = 0 ; i < numberOfIter; ++i) {
    for (auto& bus : busesMap) {
      bus->initDerivatives();
    }
    for (auto& bus : busesMap) {
      bus->evalDerivatives();
    }
  }

  duration = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - startPoint);
  elapsedTime = (duration.count()) / 1000000;

  std::cout << "elapsedTime " << elapsedTime << std::endl;

  return 0;
}
