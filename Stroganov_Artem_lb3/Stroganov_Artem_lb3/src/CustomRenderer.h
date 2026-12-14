#ifndef CUSTOM_RENDERER_H
#define CUSTOM_RENDERER_H

#include <map>
#include <string>

#include "Renderer.h"

class CustomRenderer : public Renderer {
public:
	CustomRenderer();
	bool loadConfig(const std::string& fileName, std::string& warning) override;

protected:
	std::string getSymbol(const std::string& key, const std::string& defaultSymbol) const override;
	std::string getCellColor(const std::string& key, const std::string& defaultColor) const override;

private:
	std::map<std::string, std::string> displayValues;
};

#endif