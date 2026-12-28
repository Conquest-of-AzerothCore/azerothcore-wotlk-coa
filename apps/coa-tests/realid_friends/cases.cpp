using namespace RealId;
static uint32 word(Bytes const& b, size_t& i)
{
    assert(i + 4 <= b.size()); uint32 n = 0; for (int k = 0; k < 4; ++k) n |= uint32(b[i++]) << (k * 8); return n;
}
static std::string string(Bytes const& b, size_t& i)
{
    auto n = word(b, i); assert(n <= b.size() - i); std::string s(b.begin() + i, b.begin() + i + n); i += n; return s;
}
int main()
{
    Presence p{7, "Arthas", 1, 1, 80, 1519, 0,0, false, false, false};
    Viewer ally{0, false}, horde{1, false}, gm{1, true};
    assert(Visible(ally, p) && Visible(horde, p));
    p.highRisk = true;  assert(Visible(ally, p) && !Visible(horde, p) && Visible(gm, p));
    p.highRisk = false; p.mercenary = true; assert(!Visible(ally, p) && !Visible(horde, p) && Visible(gm, p));
    p.mercenary = false; p.gm = true; assert(!Visible(ally, p) && !Visible(gm, p));
    p.gm = false; p.highRisk = true;
    auto hidden = BuildRecord(42, "n", "OldAlt", &p, horde), offline = BuildRecord(42, "n", "OldAlt", nullptr, horde);
    assert(hidden == offline && !hidden.online && hidden.displayName == "OldAlt" && hidden.charName.empty() && hidden.zone == 0);
    assert(EncodeFriendUpdate(hidden) == EncodeFriendUpdate(offline));
    auto shown = BuildRecord(42, "n", "OldAlt", &p, ally);
    assert(shown.online && shown.displayName == "Arthas" && shown.charName == "Arthas" && shown.zone == 1519);
    Presence q = p; q.guid = 8; q.name = "NewMain"; q.zone = 12; q.level = 10;
    assert(BuildRecord(42, "n", "OldAlt", &q, horde) == hidden);

    auto b = EncodeFriendUpdate(shown);
    assert(b.size() == 4 + 4 + 6 + 4 + 1 + 1 + 8 + 4 + 6 + 1 + 1 + 1 + 4 + 1 + 1);
    assert((Bytes(b.begin(), b.begin() + 4) == Bytes{0x2A, 0, 0, 0}));
    assert((Bytes(b.begin() + 4, b.begin() + 8) == Bytes{6, 0, 0, 0}));
    assert(std::string(b.begin() + 8, b.begin() + 14) == "Arthas");
    assert(b[18] == 'n' && b[19] == 1);
    assert((Bytes(b.begin() + 20, b.begin() + 28) == Bytes{7, 0, 0, 0, 0, 0, 0, 0}));
    auto off = EncodeFriendUpdate(offline);
    assert(off.size() == 4 + 4 + 6 + 4 + 1 + 1 && off.back() == 0);
    assert(EncodeResult(INVITE_SENT) == Bytes{0});
    assert(EncodeFeature(true, 123) == (Bytes{1, 123, 0, 0, 0}));
    assert((EncodeU32(0x01020304) == Bytes{4, 3, 2, 1}));

    InviteRecord inv{9, "Jaina", "inote", 1700000000};
    auto ib = EncodeInviteAdded(inv);
    size_t pi = 0;
    assert(word(ib, pi) == 9 && string(ib, pi) == "Jaina" && string(ib, pi) == "inote" && word(ib, pi) == 1700000000 && pi == ib.size());

    auto wb = EncodeWhisper(5, true, "hi");
    assert((wb == Bytes{5, 0, 0, 0, 1, 2, 0, 0, 0, 'h', 'i'}));
    assert(EncodeWhisper(5, false, "")[4] == 0);

    auto lb = EncodeList({shown}, {inv});
    size_t i = 0;
    assert(word(lb, i) == 1);
    assert(word(lb, i) == 42 && string(lb, i) == "Arthas" && string(lb, i) == "n" && lb[i++] == 1);
    assert(word(lb, i) == 7); assert(word(lb, i) == 0);
    assert(string(lb, i) == "Arthas" && lb[i++] == 1 && lb[i++] == 1 && lb[i++] == 80);
    assert(word(lb, i) == 1519 && lb[i++] == 0 && lb[i++] == 0);
    assert(word(lb, i) == 1);
    assert(word(lb, i) == 9 && string(lb, i) == "Jaina" && string(lb, i) == "inote" && word(lb, i) == 1700000000);
    assert(i == lb.size());

    PresenceTracker t;
    t.Seed(1, offline);
    assert(!t.Diff(1, hidden));
    assert(!t.Diff(1, BuildRecord(42, "n", "OldAlt", &q, horde)));
    assert(t.Diff(1, shown) == EncodeFriendUpdate(shown));
    assert(!t.Diff(1, shown));
    assert(t.Diff(1, offline) == EncodeFriendUpdate(offline));
    assert(t.Diff(1, shown).has_value());
    assert(t.Diff(2, offline).has_value());
    t.ForgetViewer(1);
    assert(t.Diff(1, offline) == EncodeFriendUpdate(offline));
    assert(!t.Diff(1, offline));
    t.ForgetFriend(1, 42);
    assert(t.Diff(1, offline).has_value());
    FriendRecord other = offline; other.presenceId = 43;
    assert(t.Diff(1, other).has_value() && !t.Diff(1, other));
    t.ForgetFriend(1, 43);
    assert(!t.Diff(1, offline) && t.Diff(1, other).has_value());

    PresenceTracker t2;
    t2.Seed(2, offline);
    t2.ForgetViewer(1); t2.ForgetFriend(1, 42);
    assert(!t2.Diff(2, offline));

    assert(ParseTarget("bob@mail.com")->byEmail && ParseTarget("bob@mail.com")->email == "bob@mail.com");
    assert(ParseTarget(" 12345 ") && !ParseTarget(" 12345 ")->byEmail && ParseTarget(" 12345 ")->accountId == 12345);
    assert(ParseTarget("  Bob@Mail.com ")->email == "Bob@Mail.com");
    assert(ParseTarget("4294967295")->accountId == 4294967295u && ParseTarget("0000000001")->accountId == 1);
    assert(!ParseTarget("Arthas") && !ParseTarget("") && !ParseTarget("   ") && !ParseTarget("99999999999"));
    assert(!ParseTarget("12a") && !ParseTarget("0") && !ParseTarget("4294967296") && !ParseTarget("00000000000"));
    assert(!ParseTarget("-5"));

    InviteThrottle th;
    for (int k = 0; k < 10; ++k) assert(th.Allow(5, 1000));
    assert(!th.Allow(5, 1000) && !th.Allow(5, 1000));
    assert(th.Allow(6, 1000));
    assert(!th.Allow(5, 1000 + 3599));
    assert(th.Allow(5, 1000 + 3600));
    for (int k = 0; k < 9; ++k) assert(th.Allow(5, 1000 + 3600));
    assert(!th.Allow(5, 1000 + 3600));

    InviteThrottle th2;
    for (int k = 0; k < 10; ++k) assert(th2.Allow(7, 100));
    assert(!th2.Allow(7, 3000));
    assert(th2.Allow(7, 3700));

    assert(SenderResult(ParseTarget("x@y"), true, 0) == INVITE_SENT);
    assert(SenderResult(ParseTarget("x@y"), true, 99) == INVITE_SENT);
    assert(SenderResult(ParseTarget("x@y"), true, 100) == FRIEND_LIMIT);
    assert(SenderResult(std::nullopt, true, 0) == INVALID_TARGET);
    assert(SenderResult(std::nullopt, false, 100) == INVALID_TARGET);
    assert(SenderResult(ParseTarget("x@y"), false, 100) == THROTTLED);

    {
        Presence normalA{1, "A", 1, 1, 80, 1, 0,0, false, false, false};
        Presence normalA2{2, "A2", 1, 1, 80, 1, 0,0, false, false, false};
        Presence riskyH{3, "H", 1, 1, 80, 1, 0,1, true, false, false};
        Presence normalH{4, "NH", 1, 1, 80, 1, 0,1, false, false, false};
        Viewer vA{0, false}, vH{1, false};
        assert(WhisperBlock(true, normalA, vA, &normalA2, vA) == std::nullopt);
        assert(WhisperBlock(false, normalA, vA, nullptr, vA) == MUTED);
        assert(WhisperBlock(false, normalA, vA, &normalA2, vA) == MUTED);
        assert(WhisperBlock(true, normalA, vA, nullptr, vA) == WHISPER_OFFLINE);
        assert(WhisperBlock(true, normalA, vA, &riskyH, vH) == WHISPER_OFFLINE);
        assert(EncodeResult(*WhisperBlock(true, normalA, vA, nullptr, vA))
               == EncodeResult(*WhisperBlock(true, normalA, vA, &riskyH, vH)));
        assert(WhisperBlock(true, riskyH, vH, &normalA, vA) == WHISPER_SENDER_HIDDEN);
        assert(WhisperBlock(true, normalA, vA, &normalH, vH) == std::nullopt);
    }
    {
        Presence leaving{9, "Alt", 1, 1, 80, 1, 0,0, false, false, false};
        Viewer sameTeam{0, false}, otherTeam{1, false};
        assert(UpdateOfflineName(leaving, &otherTeam));
        assert(UpdateOfflineName(leaving, nullptr));
        leaving.highRisk = true;
        assert(!UpdateOfflineName(leaving, &otherTeam));
        assert(UpdateOfflineName(leaving, &sameTeam));
        assert(!UpdateOfflineName(leaving, nullptr));
        leaving.highRisk = false; leaving.mercenary = true;
        assert(!UpdateOfflineName(leaving, &sameTeam));
        assert(!UpdateOfflineName(leaving, nullptr));
        leaving.mercenary = false; leaving.gm = true;
        assert(!UpdateOfflineName(leaving, &sameTeam));
        assert(!UpdateOfflineName(leaving, nullptr));
    }
    {
        assert(TruncateUtf8("hello", 3) == "hel" && TruncateUtf8("hi", 10) == "hi" && TruncateUtf8("", 5).empty());
        assert(TruncateUtf8("hello", 0).empty());
        std::string const two = "\xC3\xA9", three = "\xE2\x82\xAC", four = "\xF0\x9F\x98\x80";
        assert(TruncateUtf8("a" + two + "b", 2) == "a" + two);
        assert(TruncateUtf8(two + two, 1) == two);
        assert(TruncateUtf8("a" + three + "b", 1) == "a" && TruncateUtf8("a" + three + "b", 2) == "a" + three);
        assert(TruncateUtf8(three + three, 1) == three);
        assert(TruncateUtf8("a" + four + "b", 2) == "a" + four && TruncateUtf8(four + four, 1) == four);
        std::string many;
        for (int k = 0; k < 256; ++k) many += four;
        std::string const cut = TruncateUtf8(many, WhisperMaxChars);
        assert(cut.size() == 255 * 4 && cut == many.substr(0, 255 * 4));
        assert(TruncateUtf8("\x80" "a", 5) == "a");
        assert(TruncateUtf8("a\xC3", 5) == "a");
        assert(TruncateUtf8("\xC0\xAF" "b", 5) == "b");
        assert(TruncateUtf8("\xED\xA0\x80" "c", 5) == "c");
        assert(TruncateUtf8("\xF4\x90\x80\x80" "d", 5) == "d");
        assert(TruncateUtf8("\xE0\x80\x80" "e", 5) == "e");
        assert(TruncateUtf8("\xFF" "b\xFE", 5) == "b");
        assert(TruncateUtf8("\xE2\x82" "c", 5) == "c");
        assert(TruncateUtf8("a" + four.substr(0, 3), 5) == "a");
        assert(TruncateUtf8("\x80\x80" "ab", 1) == "a");
    }
    {
        RequestLimiter r;
        for (int k = 0; k < 16; ++k) assert(r.Allow(1, 1000));
        assert(!r.Allow(1, 1000));
        assert(!r.Allow(1, 1249));
        assert(r.Allow(1, 1250) && !r.Allow(1, 1250));
        assert(r.Allow(2, 1000));
        r.Prune(1100);
        assert(r.Tracked() == 2);
        r.Prune(1250);
        assert(r.Tracked() == 1);
        r.Prune(5250);
        assert(r.Tracked() == 0);
        for (int k = 0; k < 16; ++k) assert(r.Allow(1, 9000));
        assert(!r.Allow(1, 9000));
        assert(r.Allow(1, 9000 + 1000) && r.Allow(1, 10000) && r.Allow(1, 10000) && r.Allow(1, 10000));
        assert(!r.Allow(1, 10000));
        assert(!r.Allow(1, 5000));
    }
    {
        static_assert(FILTERED == 7);
        assert(EncodeResult(FILTERED) == Bytes{7});
        static_assert(HelloCooldownMs == 5000);
        HelloCooldown h;
        assert(h.Allow(1, 1000));
        assert(!h.Allow(1, 1000) && !h.Allow(1, 5999));
        assert(h.Allow(2, 1000));
        assert(h.Allow(1, 6000) && !h.Allow(1, 6001));
        assert(!h.Allow(1, 500));
        h.Prune(10999);
        assert(h.Tracked() == 1);
        h.Prune(11000);
        assert(h.Tracked() == 0);
        assert(h.Allow(1, 11000));
    }
    {
        assert(InviteNoteAllowed(false, false, 1, 1));
        assert(InviteNoteAllowed(false, false, 80, 0));
        assert(!InviteNoteAllowed(true, false, 80, 1));
        assert(!InviteNoteAllowed(false, true, 80, 1));
        assert(!InviteNoteAllowed(false, false, 9, 10));
        assert(InviteNoteAllowed(false, false, 10, 10));
    }
    {
        assert(NoteTextAllowed("") && NoteTextAllowed("hi, it's me") && NoteTextAllowed("gr\xC3\xBC\xC3\x9F" "e"));
        assert(!NoteTextAllowed("line\nbreak") && !NoteTextAllowed("tab\there") && !NoteTextAllowed(std::string("a\0b", 3)));
        assert(!NoteTextAllowed("del\x7F") && !NoteTextAllowed("|cffff0000red|r") && !NoteTextAllowed("|Hitem:1|h[x]|h"));
    }
    {
        Presence alt{9, "NewAlt", 1, 2, 10, 14, 0, 1, false, false, false};
        Viewer const enemy{0, false};
        std::string stored = "OldMain";
        auto const seen = BuildRecord(5, "", stored, &alt, enemy);
        assert(seen.online && LearnsName(seen, stored));
        stored = seen.charName;
        assert(!LearnsName(seen, stored));
        alt.highRisk = true;
        auto const hiddenNow = BuildRecord(5, "", stored, &alt, enemy);
        auto const loggedOut = BuildRecord(5, "", stored, nullptr, enemy);
        assert(!hiddenNow.online && hiddenNow == loggedOut && hiddenNow.displayName == "NewAlt");
        assert(!LearnsName(hiddenNow, "OldMain") && !LearnsName(loggedOut, "OldMain"));
    }
    return 0;
}
