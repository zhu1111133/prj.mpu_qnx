#include <cstdio>
#include <unistd.h>
#include <dirent.h>
#include <cstdlib>

#include <iostream>
#include <regex>
#include <string>
#include <vector>

#include "XmlToolParser.h"

using namespace std;

XmlToolParser::XmlToolParser(
        PrdNodeHandler &handler,
        const std::string &system_config_dir,
        const std::string &components_dir,
        const std::string& xmlfiles_collect_reg,
        prd::Xml2Proxy &xml2_proxy)
    : prd::xml::PrdEntityXmlParser(handler, system_config_dir, components_dir, xml2_proxy)
    , system_config_dir_(system_config_dir)
    , xmlfiles_collect_reg_(xmlfiles_collect_reg)
{
    prepatch_useless_xmlfile();
}

XmlToolParser::XmlToolParser(
        PrdNodeHandler &handler,
        const std::string &system_config_dir,
        const std::string &components_dir,
        prd::Xml2Proxy &xml2_proxy)
    : prd::xml::PrdEntityXmlParser(handler, system_config_dir, components_dir, xml2_proxy)
    , system_config_dir_(system_config_dir)
{
    prepatch_useless_xmlfile();
}

void XmlToolParser::ParseThroughRegex(LaunchMode mode)
{
    struct dirent *entry = nullptr;
    DIR *dp = nullptr;
    dp = opendir(system_config_dir_.c_str());
    std::regex reg(xmlfiles_collect_reg_);

    if (dp == nullptr) {
        return;
    }

    while ((entry = readdir(dp))) {
        if (std::regex_match(entry->d_name, reg) && (entry->d_type == DT_REG)) {
            bool useless = is_useless_xmlfile(entry->d_name);
            if (useless)
                continue;

            mode_ = mode;
            handleEntityXmlFile(entry->d_name);
        }
    }

    closedir(dp);
}

void XmlToolParser::ParseThroughEntityXml(const std::string &filename, LaunchMode mode)
{
    Entities entities;
    XmlToolParser::getEntitiesInfo(filename, entities);
    mode_ = mode;

    XmlParser::ParseThroughEntities(entities);
}

void XmlToolParser::error_handle()
{
    abort(); // trigger compile error if xml is not in good format
}

void XmlToolParser::getEntitiesInfo(const std::string& filename, Entities& entities)
{
    XmlParser::GetEntitiesInfo(filename, entities);

    // remove useless ones
    for (auto iter = entities.index.begin(); iter != entities.index.end(); ++iter) {
        bool useless = is_useless_xmlfile(entities.map[*iter]);
        if (useless) {
            entities.map.erase(*iter);
            iter = entities.index.erase(iter);
            --iter;
        }
    }
}

void XmlToolParser::prepatch_useless_xmlfile()
{
    useless_nodenames_.push_back("SLM_Lmk.xml");
    useless_nodenames_.push_back("PRD_Lmk.xml");
    useless_nodenames_.push_back("SLM_Ham.xml");
    useless_nodenames_.push_back("PRD_Ham.xml");
}

bool XmlToolParser::is_useless_xmlfile(const std::string& filename) const
{
    return std::count(useless_nodenames_.begin(), useless_nodenames_.end(), filename) > 0;
}