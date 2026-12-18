using namespace RealId;
using u8 = std::uint8_t;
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
    Presence p{7, "Arthas", 1, 1, 80, 1519, 0, /*team*/0, false, false, false};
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

    // Presence diffing: per (viewer, friend), a hidden change must not leak.
    PresenceTracker t;
    t.Seed(1, offline);
    assert(!t.Diff(1, hidden));                          // hidden == offline: nothing to send
    assert(t.Diff(1, shown) == EncodeFriendUpdate(shown));
    assert(!t.Diff(1, shown));                           // unchanged
    assert(t.Diff(1, offline) == EncodeFriendUpdate(offline));
    assert(t.Diff(1, shown).has_value());
    assert(t.Diff(2, offline).has_value());              // unknown viewer: always send
    t.ForgetViewer(1);
    assert(t.Diff(1, offline) == EncodeFriendUpdate(offline));  // unknown again
    assert(!t.Diff(1, offline));
    t.ForgetFriend(1, 42);
    assert(t.Diff(1, offline).has_value());
    FriendRecord other = offline; other.presenceId = 43;
    assert(t.Diff(1, other).has_value() && !t.Diff(1, other));  // keyed by presenceId
    t.ForgetFriend(1, 43);
    assert(!t.Diff(1, offline) && t.Diff(1, other).has_value());
    return 0;
}
