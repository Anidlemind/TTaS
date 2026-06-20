#include <SFML/Graphics.hpp>
#include "../Classes/Object.h"
#include <memory>

class ObjectCreator {
 public:
  virtual std::shared_ptr<Object> create(float, float, std::string) const = 0;
};

class BlockCreator : public ObjectCreator {
 public:
  std::shared_ptr<Object> create(float, float, std::string) const override;
};

class OrbCreator : public ObjectCreator {
 public:
  std::shared_ptr<Object> create(float, float, std::string) const override;
};

class SpikeCreator : public ObjectCreator {
 public:
  std::shared_ptr<Object> create(float, float, std::string) const override;
};

class PortalCreator : public ObjectCreator {
 public:
  std::shared_ptr<Object> create(float, float, std::string) const override;
};