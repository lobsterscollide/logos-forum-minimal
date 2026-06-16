#pragma once

#include "rep_forum_source.h"
#include "logos_ui_plugin_context.h"

class ForumBackend : public ForumSimpleSource,
                     public LogosUiPluginContext
{
public:
    int add(int a, int b) override;
};
