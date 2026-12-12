/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef COA_ASCENSION_PING_CONFIG_H
#define COA_ASCENSION_PING_CONFIG_H

namespace AscensionPingConfig
{
class TestOverride
{
public:
    explicit TestOverride(bool enabled);
    ~TestOverride();
    TestOverride(TestOverride const&) = delete;
    TestOverride& operator=(TestOverride const&) = delete;

    void SetEnabled(bool enabled);
};
}

#endif
