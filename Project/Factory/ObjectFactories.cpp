#include "ObjectFactories.h"

std::shared_ptr<Object> BlockCreator::create(float x, float y, std::string type) const {
  Block block(x, y, {25, 25}, type);
  return std::make_shared<Block>(block);
}

std::shared_ptr<Object> OrbCreator::create(float x, float y, std::string type) const {
  Orb orb(x, y, {25, 25}, type);
  return std::make_shared<Orb>(orb);
}

std::shared_ptr<Object> SpikeCreator::create(float x, float y, std::string type) const {
  Spike spike(x, y, {25, 25}, type);
  return std::make_shared<Spike>(spike);
}

std::shared_ptr<Object> PortalCreator::create(float x, float y, std::string type) const {
  Portal portal(x, y, {25, 25}, type);
  return std::make_shared<Portal>(portal);
}
