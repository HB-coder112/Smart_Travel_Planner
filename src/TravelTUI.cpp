// TravelTUI.cpp - a modern terminal interface for Smart Travel Planner.
// It reuses the data structures, graph and route finder from Structures.cpp.
//
// Build: g++ -std=c++17 src/TravelTUI.cpp -o planner-tui -lncursesw

#include "Structures.cpp"
#include <ncurses/ncurses.h>
#include <clocale>
#include <ctime>
#include <sstream>
#include <cstdlib>

// ---------------------------------------------------------------- colours ---

enum Color
{
    C_ACCENT = 1,
    C_MUTED,
    C_TEXT,
    C_SELECT,
    C_GOOD,
    C_WARN,
    C_BAD,
    C_BORDER,
    C_VALUE,
    C_HEAD,
    C_DIM,
    C_BAR
};

static void initTheme()
{
    start_color();
    int bg = (use_default_colors() == ERR) ? COLOR_BLACK : -1;

    bool rich = COLORS >= 256;
    auto pick = [rich](int shade, int basic)
    { return rich ? shade : basic; };

    init_pair(C_ACCENT, pick(44, COLOR_CYAN), bg);
    init_pair(C_MUTED, pick(245, COLOR_WHITE), bg);
    init_pair(C_TEXT, pick(253, COLOR_WHITE), bg);
    init_pair(C_SELECT, pick(16, COLOR_BLACK), pick(44, COLOR_CYAN));
    init_pair(C_GOOD, pick(114, COLOR_GREEN), bg);
    init_pair(C_WARN, pick(215, COLOR_YELLOW), bg);
    init_pair(C_BAD, pick(203, COLOR_RED), bg);
    init_pair(C_BORDER, pick(240, COLOR_BLUE), bg);
    init_pair(C_VALUE, pick(231, COLOR_WHITE), bg);
    init_pair(C_HEAD, pick(215, COLOR_YELLOW), bg);
    init_pair(C_DIM, pick(243, COLOR_WHITE), bg);
    init_pair(C_BAR, pick(37, COLOR_CYAN), bg);
}

// ------------------------------------------------------------------ utf8 ---

static int utf8Len(const string &s)
{
    int n = 0;
    for (unsigned char c : s)
        if ((c & 0xC0) != 0x80)
            n++;
    return n;
}

static string utf8Cut(const string &s, int maxCols)
{
    string out;
    int n = 0;
    for (size_t i = 0; i < s.size();)
    {
        unsigned char c = s[i];
        int bytes = 1;
        if ((c & 0xE0) == 0xC0)
            bytes = 2;
        else if ((c & 0xF0) == 0xE0)
            bytes = 3;
        else if ((c & 0xF8) == 0xF0)
            bytes = 4;
        if (n + 1 > maxCols)
            break;
        out.append(s, i, bytes);
        i += bytes;
        n++;
    }
    return out;
}

static string pad(const string &s, int width)
{
    int n = utf8Len(s);
    if (n >= width)
        return utf8Cut(s, width);
    return s + string(width - n, ' ');
}

static string shortRegion(string region)
{
    if (region == "Khyber Pakhtunkhwa")
        return "KPK";
    if (region == "Gilgit-Baltistan")
        return "GB";
    return utf8Cut(region, 12);
}

static string repeat(const string &s, int n)
{
    string out;
    for (int i = 0; i < n; i++)
        out += s;
    return out;
}

static string fmt(double v, int decimals = 0)
{
    ostringstream o;
    o.setf(ios::fixed);
    o.precision(decimals);
    o << v;
    return o.str();
}

static string money(double v)
{
    long n = (long)(v + 0.5);
    string s = to_string(n);
    string out;
    int count = 0;
    for (int i = (int)s.size() - 1; i >= 0; i--)
    {
        out.insert(out.begin(), s[i]);
        if (++count % 3 == 0 && i > 0)
            out.insert(out.begin(), ',');
    }
    return out;
}

// --------------------------------------------------------------- drawing ---

static void put(int y, int x, const string &text, int attr = 0)
{
    attron(attr);
    mvaddstr(y, x, text.c_str());
    attroff(attr);
}

static void putRight(int y, int width, const string &text, int attr = 0)
{
    int len = utf8Len(text);
    put(y, max(0, width - len), text, attr);
}

static void fillArea(int y, int x, int h, int w, chtype ch)
{
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++)
            mvaddch(y + i, x + j, ch);
}

// Rounded border panel with an optional title on the top border.
static void drawPanel(int y, int x, int h, int w, const string &title = "", int border = C_BORDER)
{
    if (h < 2 || w < 2)
        return;
    string line = repeat("─", max(0, w - 2));
    put(y, x, "╭" + line + "╮", COLOR_PAIR(border));
    put(y + h - 1, x, "╰" + line + "╯", COLOR_PAIR(border));
    for (int i = 1; i < h - 1; i++)
    {
        put(y + i, x, "│", COLOR_PAIR(border));
        put(y + i, x + w - 1, "│", COLOR_PAIR(border));
        put(y + i, x + 1, string(w - 2, ' '), 0);
    }
    if (!title.empty())
    {
        string t = " " + title + " ";
        t = utf8Cut(t, w - 4);
        put(y, x + 2, t, COLOR_PAIR(C_ACCENT) | A_BOLD);
    }
}

static void divider(int y, int x, int w)
{
    put(y, x, repeat("─", w), COLOR_PAIR(C_BORDER));
}

// -------------------------------------------------------------- the app ---

enum Screen
{
    S_DASH = 0,
    S_LOC,
    S_ROUTES,
    S_FIND,
    S_EXPLORE,
    S_HISTORY,
    S_QUIT
};

static const char *menuItems[] = {
    "Dashboard",
    "Locations",
    "Routes",
    "Find Route",
    "Explore",
    "History",
    "Save & Quit"};

static const int menuCount = 7;

class Tui
{
    Graph graph;
    vector<TravelRecord> history;

    int screen = S_DASH;
    int menuSel = 0;
    int focus = 0; // 0 = sidebar, 1 = content
    string status;
    int statusKind = 0; // 0 info, 1 good, 2 warn, 3 error
    time_t statusAt = 0;
    bool forceRedraw = false;

    // Locations screen
    int locSel = 0, locScroll = 0;
    string locFilter;

    // Routes screen
    int routeSel = 0, routeScroll = 0;

    // Find screen
    int findField = 0; // 0 from, 1 to, 2 preference
    int fromID = -1, toID = -1, prefIdx = 0;
    RouteFinder::RouteResult result;
    bool hasResult = false;
    int compareSel = 0;

    // Explore screen
    int exploreFrom = -1;
    bool exploreDFS = false;
    int exploreScroll = 0;
    vector<int> exploreOrder;

    // History screen
    int histSel = 0, histScroll = 0;

    static const char *prefName(int i)
    {
        static const char *names[] = {"Shortest", "Fastest", "Cheapest"};
        return names[i];
    }

public:
    void run()
    {
        FileManager::loadLocations(graph);
        FileManager::loadRoutes(graph);
        FileManager::loadHistory(history);

#ifdef _WIN32
        system("chcp 65001 > nul");  // switch the console to UTF-8
        setlocale(LC_ALL, ".UTF-8"); // tell ncurses the text is UTF-8
#else
        setlocale(LC_ALL, "");
#endif
        initscr();
        cbreak();
        noecho();
        keypad(stdscr, TRUE);
        curs_set(0);
        initTheme();
        timeout(1000); // let the clock tick

        bool running = true;
        while (running)
        {
            render();
            int ch = getch();
            if (ch == ERR)
                continue;
            running = handle(ch);
        }

        FileManager::saveLocations(graph);
        FileManager::saveRoutes(graph);
        FileManager::saveHistory(history);

        endwin();
    }

private:
    // ---------------------------------------------------------- helpers ---

    void setStatus(const string &text, int kind = 0)
    {
        status = text;
        statusKind = kind;
        statusAt = time(nullptr);
    }

    template <typename F>
    string captured(F fn)
    {
        ostringstream out;
        streambuf *old = cout.rdbuf(out.rdbuf());
        fn();
        cout.rdbuf(old);
        string text = out.str();
        while (!text.empty() && (text.back() == '\n' || text.back() == ' '))
            text.pop_back();
        return text;
    }

    const Location *locByID(int id)
    {
        return graph.findLocationById(id);
    }

    string cityName(int id)
    {
        const Location *loc = locByID(id);
        return loc ? loc->name : ("#" + to_string(id));
    }

    vector<const Location *> filteredLocations()
    {
        vector<const Location *> all = graph.listLocations();
        if (locFilter.empty())
            return all;
        vector<const Location *> out;
        string needle = Graph::toLower(locFilter);
        for (auto *loc : all)
        {
            if (Graph::toLower(loc->name).find(needle) != string::npos ||
                Graph::toLower(loc->region).find(needle) != string::npos ||
                to_string(loc->id).find(needle) != string::npos)
                out.push_back(loc);
        }
        return out;
    }

    struct RouteRow
    {
        int from, to;
        double dist, time, cost;
    };

    vector<RouteRow> routeRows()
    {
        vector<RouteRow> rows;
        for (auto *loc : graph.listLocations())
            for (const Edge &e : graph.routesOf(*loc))
                if (e.destinationID > loc->id)
                    rows.push_back({loc->id, e.destinationID, e.distance, e.travelTime, e.travelCost});
        sort(rows.begin(), rows.end(), [](const RouteRow &a, const RouteRow &b)
             {
            if (a.from != b.from)
                return a.from < b.from;
            return a.to < b.to; });
        return rows;
    }

    int degreeOf(const Location &loc) const
    {
        return (int)graph.routesOf(loc).size();
    }

    // ---------------------------------------------------------- modals ---

    bool promptText(const string &title, const string &label, string &value,
                    bool numeric = false, int maxLen = 32)
    {
        forceRedraw = true;
        int H, W;
        getmaxyx(stdscr, H, W);
        int w = min(W - 4, 56);
        int h = 7;
        int y = (H - h) / 2;
        int x = (W - w) / 2;

        string buffer = value;
        while (true)
        {
            fillArea(y, x, h, w, ' ');
            drawPanel(y, x, h, w, title, C_ACCENT);
            put(y + 2, x + 3, label, COLOR_PAIR(C_MUTED));
            put(y + 3, x + 3, " " + buffer + " ", COLOR_PAIR(C_TEXT));
            put(y + 3, x + 4 + utf8Len(buffer), "▏", COLOR_PAIR(C_ACCENT) | A_BLINK);
            put(y + 5, x + 3, "Enter to accept · Esc to cancel", COLOR_PAIR(C_DIM));
            move(y + 3, x + 4 + utf8Len(buffer));
            refresh();

            int ch = getch();
            if (ch == 27)
                return false;
            if (ch == '\n' || ch == '\r' || ch == KEY_ENTER)
            {
                value = buffer;
                return !buffer.empty();
            }
            if (ch == KEY_BACKSPACE || ch == 127 || ch == 8)
            {
                if (!buffer.empty())
                {
                    while (!buffer.empty() && ((unsigned char)buffer.back() & 0xC0) == 0x80)
                        buffer.pop_back();
                    if (!buffer.empty())
                        buffer.pop_back();
                }
            }
            else if (ch >= 32 && ch < 127 && utf8Len(buffer) < maxLen)
            {
                if (numeric && !(isdigit(ch) || (ch == '.' && buffer.find('.') == string::npos)))
                    continue;
                buffer += (char)ch;
            }
        }
    }

    // Dropdown list of cities with type-to-filter.
    bool pickCity(const string &title, int &cityID)
    {
        forceRedraw = true;
        int H, W;
        getmaxyx(stdscr, H, W);
        int w = min(W - 6, 52);
        int h = min(H - 4, 20);
        int y = (H - h) / 2;
        int x = (W - w) / 2;

        string query;
        int sel = 0, scroll = 0;
        while (true)
        {
            vector<const Location *> all = graph.listLocations();
            vector<const Location *> list;
            string needle = Graph::toLower(query);
            for (auto *loc : all)
                if (needle.empty() ||
                    Graph::toLower(loc->name).find(needle) != string::npos ||
                    Graph::toLower(loc->region).find(needle) != string::npos)
                    list.push_back(loc);

            if (sel >= (int)list.size())
                sel = max(0, (int)list.size() - 1);
            int visible = h - 6;
            if (sel < scroll)
                scroll = sel;
            if (sel >= scroll + visible)
                scroll = sel - visible + 1;

            fillArea(y, x, h, w, ' ');
            drawPanel(y, x, h, w, title, C_ACCENT);
            put(y + 2, x + 3, "Search", COLOR_PAIR(C_MUTED));
            put(y + 2, x + 12, query + "▏", COLOR_PAIR(C_TEXT));
            divider(y + 3, x + 1, w - 2);

            if (list.empty())
                put(y + 5, x + 3, "No city matches.", COLOR_PAIR(C_BAD));

            for (int i = 0; i < visible && scroll + i < (int)list.size(); i++)
            {
                const Location *loc = list[scroll + i];
                bool active = (scroll + i) == sel;
                string line = " " + pad(loc->name, 22) + pad(loc->region, 20) +
                              to_string(loc->id);
                if (active)
                    put(y + 4 + i, x + 2, pad(line, w - 4), COLOR_PAIR(C_SELECT) | A_BOLD);
                else
                {
                    put(y + 4 + i, x + 2, pad(line, w - 4), COLOR_PAIR(C_TEXT));
                }
            }
            put(y + h - 2, x + 3, "type to filter · ↑↓ move · Enter select", COLOR_PAIR(C_DIM));
            refresh();

            int ch = getch();
            if (ch == 27)
                return false;
            if (ch == KEY_UP)
                sel = max(0, sel - 1);
            else if (ch == KEY_DOWN)
                sel = min((int)list.size() - 1, sel + 1);
            else if (ch == KEY_PPAGE)
                sel = max(0, sel - visible);
            else if (ch == KEY_NPAGE)
                sel = min((int)list.size() - 1, sel + visible);
            else if (ch == '\n' || ch == '\r' || ch == KEY_ENTER)
            {
                if (!list.empty())
                {
                    cityID = list[sel]->id;
                    return true;
                }
            }
            else if (ch == KEY_BACKSPACE || ch == 127 || ch == 8)
            {
                if (!query.empty())
                {
                    while (!query.empty() && ((unsigned char)query.back() & 0xC0) == 0x80)
                        query.pop_back();
                    if (!query.empty())
                        query.pop_back();
                    sel = 0;
                    scroll = 0;
                }
            }
            else if (ch >= 32 && ch < 127 && query.size() < 24)
            {
                query += (char)ch;
                sel = 0;
                scroll = 0;
            }
        }
    }

    bool confirm(const string &question)
    {
        forceRedraw = true;
        int H, W;
        getmaxyx(stdscr, H, W);
        int w = min(W - 4, 58);
        int h = 7;
        int y = (H - h) / 2;
        int x = (W - w) / 2;

        fillArea(y, x, h, w, ' ');
        drawPanel(y, x, h, w, "Confirm", C_WARN);
        put(y + 2, x + 3, utf8Cut(question, w - 6), COLOR_PAIR(C_TEXT));
        put(y + 4, x + 3, "[Y] yes        [N] no", COLOR_PAIR(C_MUTED));
        refresh();

        while (true)
        {
            int ch = getch();
            if (ch == 'y' || ch == 'Y')
                return true;
            if (ch == 'n' || ch == 'N' || ch == 27)
                return false;
        }
    }

    // -------------------------------------------------------- rendering ---

    void render()
    {
        int H, W;
        getmaxyx(stdscr, H, W);
        erase();
        if (forceRedraw)
        {
            clearok(stdscr, TRUE);
            forceRedraw = false;
        }

        if (H < 18 || W < 62)
        {
            put(0, 0, "Terminal too small. Please use at least 62x18.", COLOR_PAIR(C_BAD) | A_BOLD);
            refresh();
            return;
        }

        drawFrame(H, W);
        // Blank the inside of the frame so no old popup text can survive.
        fillArea(3, 1, H - 6, W - 2, ' ');
        drawSidebar(H);
        drawBody(H, W);
        drawFooter(H, W);
        refresh();
    }

    void drawFrame(int H, int W)
    {
        string line = repeat("─", W - 2);
        put(0, 0, "╭" + line + "╮", COLOR_PAIR(C_BORDER));
        put(H - 1, 0, "╰" + line + "╯", COLOR_PAIR(C_BORDER));
        for (int i = 1; i < H - 1; i++)
        {
            put(i, 0, "│", COLOR_PAIR(C_BORDER));
            put(i, W - 1, "│", COLOR_PAIR(C_BORDER));
        }

        // Header
        put(1, 3, "✦", COLOR_PAIR(C_ACCENT) | A_BOLD);
        put(1, 5, "SMART TRAVEL PLANNER", COLOR_PAIR(C_ACCENT) | A_BOLD);
        string tag = "Pakistan Road Network";
        putRight(1, W - 3, tag, COLOR_PAIR(C_MUTED));

        char clock[16];
        time_t now = time(nullptr);
        strftime(clock, sizeof(clock), "%H:%M", localtime(&now));
        putRight(1, W - 6 - (int)tag.size(), string(clock) + "  ", COLOR_PAIR(C_DIM));

        put(2, 0, "├" + repeat("─", W - 2) + "┤", COLOR_PAIR(C_BORDER));
    }

    void drawSidebar(int H)
    {
        int top = 3;
        int height = H - 6;
        int leftWidth = 24;

        drawPanel(top, 1, height, leftWidth, "Menu");

        int y = top + 2;
        for (int i = 0; i < menuCount; i++)
        {
            bool selected = (i == menuSel);
            string label = " " + string(menuItems[i]);
            string glyph = (screen == i) ? "●" : " ";
            string text = " " + glyph + " " + pad(string(menuItems[i]), leftWidth - 7);
            if (selected)
            {
                int attr = COLOR_PAIR(focus == 0 ? C_SELECT : C_ACCENT);
                put(y + i, 2, text, attr | (focus == 0 ? A_BOLD : 0));
            }
            else
            {
                put(y + i, 2, text, COLOR_PAIR(screen == i ? C_ACCENT : C_TEXT));
            }
        }

        // Network snapshot under the menu
        int infoY = top + height - 7;
        if (infoY <= top + menuCount + 1)
            return;
        put(infoY, 3, "NETWORK", COLOR_PAIR(C_DIM) | A_BOLD);
        put(infoY + 1, 3, pad("cities", 12) + fmt((double)graph.listLocations().size(), 0),
            COLOR_PAIR(C_MUTED));
        put(infoY + 2, 3, pad("routes", 12) + fmt((double)graph.routeCount(), 0),
            COLOR_PAIR(C_MUTED));
        put(infoY + 3, 3, pad("history", 12) + fmt((double)history.size(), 0),
            COLOR_PAIR(C_MUTED));
        put(infoY + 5, 3, "Tab switches pane", COLOR_PAIR(C_DIM));
    }

    void drawBody(int H, int W)
    {
        int top = 3;
        int height = H - 6;
        int x = 25;
        int width = W - 26;
        switch (screen)
        {
        case S_DASH:
            drawDashboard(top, x, height, width);
            break;
        case S_LOC:
            drawLocations(top, x, height, width);
            break;
        case S_ROUTES:
            drawRoutes(top, x, height, width);
            break;
        case S_FIND:
            drawFind(top, x, height, width);
            break;
        case S_EXPLORE:
            drawExplore(top, x, height, width);
            break;
        case S_HISTORY:
            drawHistory(top, x, height, width);
            break;
        }
    }

    void drawFooter(int H, int W)
    {
        put(H - 3, 0, "├" + repeat("─", W - 2) + "┤", COLOR_PAIR(C_BORDER));

        string hint;
        switch (screen)
        {
        case S_DASH:
            hint = "↑↓ menu   Tab pane   q quit";
            break;
        case S_LOC:
            hint = "a add   e edit   d delete   / search   r reset";
            break;
        case S_ROUTES:
            hint = "a add   e edit   d delete   ↑↓ scroll";
            break;
        case S_FIND:
            hint = "↑↓ field   ←→ preference   Enter edit/run   f find";
            break;
        case S_EXPLORE:
            hint = "Enter city   b BFS   d DFS";
            break;
        case S_HISTORY:
            hint = "↑↓ scroll   c clear history";
            break;
        }
        put(H - 2, 2, utf8Cut(hint, W - 32), COLOR_PAIR(C_MUTED));

        if (!status.empty() &&
            time(nullptr) - statusAt < 12)
        {
            int color = C_MUTED;
            if (statusKind == 1)
                color = C_GOOD;
            else if (statusKind == 2)
                color = C_WARN;
            else if (statusKind == 3)
                color = C_BAD;
            string text = "● " + status;
            putRight(H - 2, W - 2, text, COLOR_PAIR(color) | A_BOLD);
        }
    }

    // -------------------------------------------------------- dashboard ---

    void drawDashboard(int top, int x, int h, int w)
    {
        vector<const Location *> cities = graph.listLocations();
        int routes = graph.routeCount();
        int regions = 0;
        {
            vector<string> seen;
            for (auto *loc : cities)
            {
                bool found = false;
                for (const string &r : seen)
                    if (r == loc->region)
                        found = true;
                if (!found)
                {
                    seen.push_back(loc->region);
                    regions++;
                }
            }
        }

        drawPanel(top, x, 6, w, "Overview");
        int cardW = max(8, (w - 8) / 4);
        string labels[] = {"CITIES", "ROUTES", "REGIONS", "SEARCHES"};
        string values[] = {to_string((int)cities.size()), to_string(routes),
                           to_string(regions), to_string((int)history.size())};
        int colors[] = {C_ACCENT, C_HEAD, C_GOOD, C_WARN};
        for (int i = 0; i < 4; i++)
        {
            int cx = x + 2 + i * (cardW + 1);
            int cw = min(cardW, x + w - 2 - cx);
            if (cw < 6)
                break;
            put(top + 2, cx + 1, pad(labels[i], cw - 1), COLOR_PAIR(C_DIM) | A_BOLD);
            put(top + 3, cx + 1, pad(values[i], cw - 1), COLOR_PAIR(colors[i]) | A_BOLD);
            if (i < 3)
                put(top + 2, cx + cw, "│", COLOR_PAIR(C_BORDER));
        }

        // Hubs
        int hubsH = min(h - 7, 12);
        drawPanel(top + 6, x, hubsH, w, "Busiest cities");

        vector<const Location *> sorted = cities;
        sort(sorted.begin(), sorted.end(), [this](const Location *a, const Location *b)
             {
            int da = degreeOf(*a), db = degreeOf(*b);
            if (da != db)
                return da > db;
            return a->name < b->name; });
        int maxDeg = sorted.empty() ? 1 : max(1, degreeOf(*sorted.front()));
        int rows = hubsH - 2;
        int barMax = max(1, w - 47);
        for (int i = 0; i < rows && i < (int)sorted.size(); i++)
        {
            const Location *loc = sorted[i];
            int deg = degreeOf(*loc);
            int barWidth = max(1, barMax * deg / maxDeg);
            put(top + 7 + i, x + 2, pad(loc->name, 17), COLOR_PAIR(C_TEXT));
            put(top + 7 + i, x + 21, pad(shortRegion(loc->region), 12), COLOR_PAIR(C_MUTED));
            put(top + 7 + i, x + 34, repeat("█", barWidth), COLOR_PAIR(C_BAR));
            put(top + 7 + i, x + 34 + barWidth, " " + to_string(deg) + " links",
                COLOR_PAIR(C_DIM));
        }

        // Recent searches
        int recentY = top + 6 + hubsH;
        int recentH = h - 6 - hubsH;
        if (recentH >= 4)
        {
            drawPanel(recentY, x, recentH, w, "Recent searches");
            int shown = 0;
            for (int i = (int)history.size() - 1; i >= 0 && shown < recentH - 2; i--, shown++)
            {
                const TravelRecord &rec = history[i];
                string line = pad(cityName(rec.sourceID), 14) + "→ " +
                              pad(cityName(rec.destID), 14) + pad(rec.preference, 9) +
                              fmt(rec.totalDistance) + " km · " +
                              fmt(rec.totalTime, 1) + " h · " +
                              money(rec.totalCost);
                put(recentY + 1 + shown, x + 2, utf8Cut(line, w - 4), COLOR_PAIR(C_TEXT));
            }
            if (history.empty())
                put(recentY + 2, x + 2, "No searches yet. Try Find Route.", COLOR_PAIR(C_DIM));
        }
    }

    // -------------------------------------------------------- locations ---

    void drawLocations(int top, int x, int h, int w)
    {
        vector<const Location *> list = filteredLocations();
        string title = "Cities · " + to_string((int)list.size());
        if (!locFilter.empty())
            title += " · filter: " + locFilter;
        drawPanel(top, x, h, w, title);

        int headerY = top + 2;
        bool narrow = w < 62;
        int nameW = narrow ? 17 : 23;
        int regionW = narrow ? 14 : 21;
        put(headerY, x + 2, utf8Cut("  " + pad("ID", 5) + pad("CITY", nameW) + pad("REGION", regionW) + "LINKS", w - 4),
            COLOR_PAIR(C_HEAD) | A_BOLD);
        divider(headerY + 1, x + 1, w - 2);

        int visible = h - 5;
        if (locSel < locScroll)
            locScroll = locSel;
        if (locSel >= locScroll + visible)
            locScroll = locSel - visible + 1;
        if (locScroll > max(0, (int)list.size() - visible))
            locScroll = max(0, (int)list.size() - visible);

        for (int i = 0; i < visible && locScroll + i < (int)list.size(); i++)
        {
            const Location *loc = list[locScroll + i];
            bool active = (locScroll + i) == locSel;
            string line = string(active ? "▸ " : "  ") + pad(to_string(loc->id), 5) +
                          pad(loc->name, nameW) +
                          pad(narrow ? shortRegion(loc->region) : loc->region, regionW) +
                          to_string(degreeOf(*loc));
            line = utf8Cut(line, w - 4);
            if (active)
                put(headerY + 2 + i, x + 2, pad(line, w - 4),
                    COLOR_PAIR(focus == 1 ? C_SELECT : C_ACCENT) | (focus == 1 ? A_BOLD : 0));
            else
                put(headerY + 2 + i, x + 2, pad(line, w - 4), COLOR_PAIR(C_TEXT));
        }
        if (list.empty())
            put(headerY + 3, x + 3, "No cities. Press a to add one.", COLOR_PAIR(C_DIM));
    }

    // ----------------------------------------------------------- routes ---

    void drawRoutes(int top, int x, int h, int w)
    {
        vector<RouteRow> rows = routeRows();
        drawPanel(top, x, h, w, "Routes · " + to_string((int)rows.size()));

        int headerY = top + 2;
        bool narrow = w < 62;
        int fromW = narrow ? 15 : 18;
        int toW = narrow ? 15 : 20;
        int kmW = narrow ? 7 : 9;
        int hrW = narrow ? 6 : 8;
        put(headerY, x + 2, utf8Cut("  " + pad("FROM", fromW) + pad("TO", toW) + pad("KM", kmW) + pad("HOURS", hrW) + "COST", w - 4),
            COLOR_PAIR(C_HEAD) | A_BOLD);
        divider(headerY + 1, x + 1, w - 2);

        int visible = h - 5;
        if (routeSel < routeScroll)
            routeScroll = routeSel;
        if (routeSel >= routeScroll + visible)
            routeScroll = routeSel - visible + 1;
        if (routeScroll > max(0, (int)rows.size() - visible))
            routeScroll = max(0, (int)rows.size() - visible);

        for (int i = 0; i < visible && routeScroll + i < (int)rows.size(); i++)
        {
            const RouteRow &r = rows[routeScroll + i];
            bool active = (routeScroll + i) == routeSel;
            string line = string(active ? "▸ " : "  ") + pad(cityName(r.from), fromW) +
                          pad(cityName(r.to), toW) + pad(fmt(r.dist), kmW) +
                          pad(fmt(r.time, 1), hrW) + money(r.cost);
            line = utf8Cut(line, w - 4);
            if (active)
                put(headerY + 2 + i, x + 2, pad(line, w - 4),
                    COLOR_PAIR(focus == 1 ? C_SELECT : C_ACCENT) | A_BOLD);
            else
                put(headerY + 2 + i, x + 2, pad(line, w - 4), COLOR_PAIR(C_TEXT));
        }
        if (rows.empty())
            put(headerY + 3, x + 3, "No routes. Press a to add one.", COLOR_PAIR(C_DIM));
    }

    // ------------------------------------------------------------- find ---

    void drawFind(int top, int x, int h, int w)
    {
        drawPanel(top, x, 7, w, "Plan a trip");

        const int labelX = x + 3;
        int fromY = top + 2, toY = top + 3, prefY = top + 4;

        auto field = [&](int y, const string &label, const string &value, bool active)
        {
            put(y, labelX, label, COLOR_PAIR(C_MUTED));
            string v = " " + value + " ";
            put(y, labelX + 12, pad(v, 22),
                active ? COLOR_PAIR(C_SELECT) | A_BOLD : COLOR_PAIR(C_TEXT));
        };

        field(fromY, "From", fromID < 0 ? "choose city…" : cityName(fromID), findField == 0);
        field(toY, "To", toID < 0 ? "choose city…" : cityName(toID), findField == 1);

        put(prefY, labelX, "Preference", COLOR_PAIR(C_MUTED));
        int px = labelX + 12;
        for (int i = 0; i < 3; i++)
        {
            string label = string(" ") + prefName(i) + " ";
            bool on = (i == prefIdx);
            put(prefY, px, label, on ? COLOR_PAIR(C_SELECT) | A_BOLD : COLOR_PAIR(C_MUTED));
            px += utf8Len(label) + 1;
        }

        string btn = "  FIND ROUTE  ";
        put(top + 5, labelX, btn, findField == 3 ? COLOR_PAIR(C_SELECT) | A_BOLD : COLOR_PAIR(C_ACCENT) | A_BOLD);
        put(top + 5, labelX + utf8Len(btn) + 2, "press Enter or f", COLOR_PAIR(C_DIM));

        int cardY = top + 7;
        int cardH = h - 7;

        if (!hasResult)
        {
            drawPanel(cardY, x, cardH, w, "Result");
            put(cardY + 2, x + 3, "Pick two cities, then press Enter on Find Route.",
                COLOR_PAIR(C_DIM));
            put(cardY + 3, x + 3, "The route uses Dijkstra on distance, time or cost.",
                COLOR_PAIR(C_DIM));
            return;
        }

        drawPanel(cardY, x, cardH, w,
                  result.found ? "Best " + result.preference + " route" : "No route");
        if (!result.found)
        {
            put(cardY + 2, x + 3, "No path connects these cities.", COLOR_PAIR(C_BAD) | A_BOLD);
            return;
        }

        // Path as a chain of city names, wrapped between names
        int row = cardY + 2;
        put(row, x + 3, "ROUTE", COLOR_PAIR(C_DIM) | A_BOLD);
        row++;
        string line;
        for (size_t i = 0; i < result.path.size(); i++)
        {
            string piece = cityName(result.path[i]);
            if (i + 1 < result.path.size())
                piece += "  ›  ";
            if (!line.empty() && utf8Len(line + piece) > w - 6)
            {
                put(row++, x + 3, line, COLOR_PAIR(C_VALUE) | A_BOLD);
                line.clear();
            }
            if (row >= cardY + cardH - 6)
                break;
            line += piece;
        }
        if (!line.empty() && row < cardY + cardH - 6)
            put(row++, x + 3, line, COLOR_PAIR(C_VALUE) | A_BOLD);

        row += 1;
        put(row, x + 3, pad("DISTANCE", 16) + pad("TIME", 14) + "COST", COLOR_PAIR(C_MUTED));
        put(row + 1, x + 3, pad(fmt(result.totalDistance) + " km", 16), COLOR_PAIR(C_ACCENT) | A_BOLD);
        put(row + 1, x + 19, pad(fmt(result.totalTime, 1) + " h", 14), COLOR_PAIR(C_ACCENT) | A_BOLD);
        put(row + 1, x + 33, money(result.totalCost) + " PKR", COLOR_PAIR(C_GOOD) | A_BOLD);

        // Compare all preferences
        int cmpY = row + 3;
        if (cmpY + 4 < cardY + cardH)
        {
            put(cmpY, x + 3, "COMPARE", COLOR_PAIR(C_DIM) | A_BOLD);
            double maxKm = 1, maxH = 1, maxCost = 1;
            RouteFinder::RouteResult options[3];
            for (int i = 0; i < 3; i++)
            {
                options[i] = RouteFinder::findRoute(graph, fromID, toID, prefName(i));
                maxKm = max(maxKm, options[i].totalDistance);
                maxH = max(maxH, options[i].totalTime);
                maxCost = max(maxCost, options[i].totalCost);
            }
            for (int i = 0; i < 3; i++)
            {
                const RouteFinder::RouteResult &o = options[i];
                string line = pad(prefName(i), 10) +
                              pad(fmt(o.totalDistance) + " km", 10) +
                              repeat("▇", (int)(6 * o.totalDistance / maxKm)) +
                              "  " + pad(fmt(o.totalTime, 1) + " h", 7) +
                              repeat("▇", (int)(4 * o.totalTime / maxH)) +
                              "  " + money(o.totalCost);
                bool best = i == prefIdx;
                put(cmpY + 1 + i, x + 3, utf8Cut(line, w - 8),
                    COLOR_PAIR(best ? C_GOOD : C_MUTED) | (best ? A_BOLD : 0));
            }
            if (cmpY + 4 < cardY + cardH)
                put(cmpY + 4, x + 3,
                    "s = save to history · route marked green matches your choice",
                    COLOR_PAIR(C_DIM));
        }
    }

    // ---------------------------------------------------------- explore ---

    void drawExplore(int top, int x, int h, int w)
    {
        drawPanel(top, x, 5, w, "Explore connections");
        put(top + 2, x + 3, "Start", COLOR_PAIR(C_MUTED));
        put(top + 2, x + 11, pad(exploreFrom < 0 ? "choose city…" : cityName(exploreFrom), 26),
            exploreFrom < 0 ? COLOR_PAIR(C_MUTED) : COLOR_PAIR(C_TEXT));
        put(top + 2, x + 40, "Order", COLOR_PAIR(C_MUTED));
        put(top + 2, x + 47, " BFS ", exploreDFS ? COLOR_PAIR(C_MUTED) : COLOR_PAIR(C_SELECT) | A_BOLD);
        put(top + 2, x + 53, " DFS ", exploreDFS ? COLOR_PAIR(C_SELECT) | A_BOLD : COLOR_PAIR(C_MUTED));

        drawPanel(top + 5, x, h - 5, w,
                  "Reachable cities" + (exploreOrder.empty() ? "" : " · " + to_string((int)exploreOrder.size())));

        if (exploreOrder.empty())
        {
            put(top + 7, x + 3, "Pick a start city. Enter visits all cities it can reach.",
                COLOR_PAIR(C_DIM));
            return;
        }
        int perRow = max(1, (w - 6) / 22);
        for (int i = (int)exploreScroll; i < (int)exploreOrder.size(); i++)
        {
            int rel = i - exploreScroll;
            int col = rel % perRow;
            int line = rel / perRow;
            int y = top + 8 + line * 2;
            if (y + 1 >= top + h - 1)
                break;
            string chip = to_string(i + 1) + ". " + cityName(exploreOrder[i]);
            put(y, x + 3 + col * 22, pad(" " + chip, 20), COLOR_PAIR(C_TEXT));
            if (i + 1 < (int)exploreOrder.size())
            {
                put(y + 1, x + 3 + col * 22 + 10, "↓", COLOR_PAIR(C_DIM));
                put(y + 1, x + 3 + col * 22, string(20, ' '), 0);
                put(y + 1, x + 3 + col * 22 + 10, "↓", COLOR_PAIR(C_DIM));
            }
        }
    }

    // ---------------------------------------------------------- history ---

    void drawHistory(int top, int x, int h, int w)
    {
        drawPanel(top, x, h, w, "Travel history · " + to_string((int)history.size()));
        int headerY = top + 2;
        bool narrow = w < 62;
        int fromW = narrow ? 13 : 16;
        int toW = narrow ? 13 : 16;
        put(headerY, x + 2, utf8Cut("  " + pad("FROM", fromW) + pad("TO", toW) + pad("PREF", 10) + pad("KM", 7) + "COST", w - 4),
            COLOR_PAIR(C_HEAD) | A_BOLD);
        divider(headerY + 1, x + 1, w - 2);

        int visible = h - 5;
        if (histSel < histScroll)
            histScroll = histSel;
        if (histSel >= histScroll + visible)
            histScroll = histSel - visible + 1;
        if (histScroll > max(0, (int)history.size() - visible))
            histScroll = max(0, (int)history.size() - visible);

        for (int i = 0; i < visible && histScroll + i < (int)history.size(); i++)
        {
            const TravelRecord &rec = history[histScroll + i];
            bool active = (histScroll + i) == histSel;
            string line = string(active ? "▸ " : "  ") + pad(cityName(rec.sourceID), fromW) +
                          pad(cityName(rec.destID), toW) + pad(rec.preference, 10) +
                          pad(fmt(rec.totalDistance), 7) + money(rec.totalCost);
            line = utf8Cut(line, w - 4);
            if (active)
                put(headerY + 2 + i, x + 2, pad(line, w - 4),
                    COLOR_PAIR(focus == 1 ? C_SELECT : C_ACCENT) | A_BOLD);
            else
                put(headerY + 2 + i, x + 2, pad(line, w - 4), COLOR_PAIR(C_TEXT));
        }
        if (history.empty())
            put(headerY + 3, x + 3, "No saved searches yet.", COLOR_PAIR(C_DIM));

        // Path of the selected record, when there is room
        if (!history.empty() && visible > 4)
        {
            int y = top + 2 + visible;
            if (y < top + h - 2)
            {
                const TravelRecord &rec = history[min(histSel, (int)history.size() - 1)];
                divider(y, x + 1, w - 2);
                // Path chips, wrapped over at most two lines
                string line;
                int row = y + 1;
                for (size_t i = 0; i < rec.path.size(); i++)
                {
                    string piece = cityName(rec.path[i]);
                    if (i + 1 < rec.path.size())
                        piece += " › ";
                    if (!line.empty() && utf8Len(line + piece) > w - 6 && row < y + 2)
                    {
                        put(row++, x + 3, line, COLOR_PAIR(C_MUTED));
                        line.clear();
                    }
                    line += piece;
                }
                if (!line.empty())
                    put(row, x + 3, utf8Cut(line, w - 6), COLOR_PAIR(C_MUTED));
            }
        }
    }

    // ------------------------------------------------------------ input ---

    int maxLocSel()
    {
        return max(0, (int)filteredLocations().size() - 1);
    }

    int maxRouteSel()
    {
        return max(0, (int)routeRows().size() - 1);
    }

    bool handle(int ch)
    {
        if (ch == KEY_RESIZE)
        {
            forceRedraw = true;
            return true;
        }
        if (ch == 'q' || ch == 'Q')
            return false;

        // Global shortcuts
        if (ch == '\t')
        {
            focus = 1 - focus;
            return true;
        }
        if (ch == KEY_LEFT)
        {
            focus = 0;
            return true;
        }
        if (focus == 0)
            return handleMenu(ch);
        return handleBody(ch);
    }

    bool handleMenu(int ch)
    {
        if (ch == KEY_UP || ch == 'k')
            menuSel = (menuSel + menuCount - 1) % menuCount;
        else if (ch == KEY_DOWN || ch == 'j')
            menuSel = (menuSel + 1) % menuCount;
        else if (ch == '\n' || ch == '\r' || ch == KEY_ENTER)
        {
            if (menuSel == S_QUIT)
                return false;
            screen = menuSel;
            focus = 1;
        }
        else if (ch >= '1' && ch <= '6')
        {
            screen = ch - '1';
            menuSel = screen;
            focus = 1;
        }
        else if (ch == KEY_RIGHT)
            focus = 1;
        return true;
    }

    bool handleBody(int ch)
    {
        switch (screen)
        {
        case S_DASH:
            if (ch == KEY_RIGHT || ch == '\n')
                focus = 0;
            break;
        case S_LOC:
            return handleLocations(ch);
        case S_ROUTES:
            return handleRoutes(ch);
        case S_FIND:
            return handleFind(ch);
        case S_EXPLORE:
            return handleExplore(ch);
        case S_HISTORY:
            return handleHistory(ch);
        }
        return true;
    }

    bool handleLocations(int ch)
    {
        vector<const Location *> list = filteredLocations();
        if (ch == KEY_UP || ch == 'k')
            locSel = max(0, locSel - 1);
        else if (ch == KEY_DOWN || ch == 'j')
            locSel = min(maxLocSel(), locSel + 1);
        else if (ch == KEY_PPAGE)
            locSel = max(0, locSel - 8);
        else if (ch == KEY_NPAGE)
            locSel = min(maxLocSel(), locSel + 8);
        else if (ch == 'a')
            addLocation();
        else if (ch == 'e')
            editLocation(list);
        else if (ch == 'd')
            deleteLocation(list);
        else if (ch == '/')
        {
            string q = locFilter;
            if (promptText("Search cities", "Name, region or id", q))
            {
                locFilter = q;
                locSel = 0;
                locScroll = 0;
            }
        }
        else if (ch == 'r')
        {
            locFilter.clear();
            locSel = 0;
            locScroll = 0;
        }
        return true;
    }

    void addLocation()
    {
        vector<const Location *> all = graph.listLocations();
        int nextID = graph.getMaxID() + 1;
        string idText = to_string(nextID);
        if (!promptText("Add city", "ID", idText, true, 8))
            return;
        int id = atoi(idText.c_str());
        if (graph.findLocationById(id))
        {
            setStatus("ID " + to_string(id) + " already exists.", 3);
            return;
        }
        string name, region;
        if (!promptText("Add city", "Name", name))
            return;
        if (graph.findLocationByName(name))
        {
            setStatus("A city with that name exists.", 3);
            return;
        }
        if (!promptText("Add city", "Region", region))
            return;
        string msg = captured([&]
                              { graph.addLocation(Location(id, name, region, true)); });
        if (graph.findLocationById(id))
        {
            setStatus("Added " + name + ".", 1);
            locFilter.clear();
        }
        else
            setStatus(msg.empty() ? "Could not add city." : msg, 3);
    }

    void editLocation(const vector<const Location *> &list)
    {
        if (list.empty())
            return;
        const Location *loc = list[min(locSel, (int)list.size() - 1)];
        int id = loc->id;
        string name = loc->name, region = loc->region;
        if (!promptText("Edit city #" + to_string(id), "Name", name))
            return;
        if (!promptText("Edit city #" + to_string(id), "Region", region))
            return;
        string msg = captured([&]
                              { graph.updateLocation(id, name, region, true); });
        setStatus(msg.empty() ? "Updated." : msg, 1);
    }

    void deleteLocation(const vector<const Location *> &list)
    {
        if (list.empty())
            return;
        const Location *loc = list[min(locSel, (int)list.size() - 1)];
        if (!confirm("Remove " + loc->name + " and all of its routes?"))
            return;
        string msg = captured([&]
                              { graph.removeLocation(loc->id); });
        setStatus(msg.empty() ? "Removed." : msg, 2);
        if (locSel > maxLocSel())
            locSel = maxLocSel();
    }

    bool handleRoutes(int ch)
    {
        if (ch == KEY_UP || ch == 'k')
            routeSel = max(0, routeSel - 1);
        else if (ch == KEY_DOWN || ch == 'j')
            routeSel = min(maxRouteSel(), routeSel + 1);
        else if (ch == KEY_PPAGE)
            routeSel = max(0, routeSel - 8);
        else if (ch == KEY_NPAGE)
            routeSel = min(maxRouteSel(), routeSel + 8);
        else if (ch == 'a')
            addRoute();
        else if (ch == 'e')
            editRoute();
        else if (ch == 'd')
            deleteRoute();
        return true;
    }

    void addRoute()
    {
        int src = -1, dst = -1;
        if (!pickCity("Route from", src))
            return;
        if (!pickCity("Route to", dst))
            return;
        if (src == dst)
        {
            setStatus("A city cannot connect to itself.", 3);
            return;
        }
        if (graph.findRoute(src, dst))
        {
            setStatus("That route exists. Edit it instead.", 3);
            return;
        }
        string km = "100", hrs = "1.5", cost = "2000";
        if (!promptText("New route", "Distance (km)", km, true))
            return;
        if (!promptText("New route", "Time (hours)", hrs, true))
            return;
        if (!promptText("New route", "Cost (PKR)", cost, true))
            return;
        string msg = captured([&]
                              { graph.addRoute(src, dst, atof(km.c_str()), atof(hrs.c_str()), atof(cost.c_str()), false); });
        if (graph.findRoute(src, dst))
            setStatus("Route " + cityName(src) + " → " + cityName(dst) + " added.", 1);
        else
            setStatus(msg.empty() ? "Could not add route." : msg, 3);
    }

    RouteRow selectedRoute()
    {
        vector<RouteRow> rows = routeRows();
        if (rows.empty())
            return {0, 0, 0, 0, 0};
        return rows[min(routeSel, (int)rows.size() - 1)];
    }

    void editRoute()
    {
        RouteRow row = selectedRoute();
        if (row.from == 0)
            return;
        string km = fmt(row.dist, 1), hrs = fmt(row.time, 1), cost = fmt(row.cost);
        if (!promptText("Edit route", "Distance (km)", km, true))
            return;
        if (!promptText("Edit route", "Time (hours)", hrs, true))
            return;
        if (!promptText("Edit route", "Cost (PKR)", cost, true))
            return;
        string msg = captured([&]
                              { graph.updateRoute(row.from, row.to, atof(km.c_str()), atof(hrs.c_str()), atof(cost.c_str())); });
        setStatus(msg.empty() ? "Route updated." : msg, 1);
    }

    void deleteRoute()
    {
        RouteRow row = selectedRoute();
        if (row.from == 0)
            return;
        if (!confirm("Remove route " + cityName(row.from) + " → " + cityName(row.to) + "?"))
            return;
        string msg = captured([&]
                              { graph.removeRoute(row.from, row.to); });
        setStatus(msg.empty() ? "Route removed." : msg, 2);
        if (routeSel > maxRouteSel())
            routeSel = maxRouteSel();
    }

    bool handleFind(int ch)
    {
        if (ch == KEY_UP)
            findField = (findField + 3) % 4;
        else if (ch == KEY_DOWN || ch == '\t')
            findField = (findField + 1) % 4;
        else if (ch == KEY_LEFT && findField == 2)
            prefIdx = (prefIdx + 2) % 3;
        else if (ch == KEY_RIGHT && findField == 2)
            prefIdx = (prefIdx + 1) % 3;
        else if (ch == 's' && hasResult && result.found)
        {
            history.push_back(TravelRecord(fromID, toID, result.preference, result.path,
                                           result.totalDistance, result.totalTime, result.totalCost));
            setStatus("Saved to history.", 1);
        }
        else if (ch == '\n' || ch == '\r' || ch == KEY_ENTER || ch == 'f')
        {
            if (findField == 0)
            {
                if (pickCity("From", fromID))
                    findField = 1;
            }
            else if (findField == 1)
            {
                if (pickCity("To", toID))
                    findField = 2;
            }
            else if (findField == 2 && ch == KEY_ENTER)
                prefIdx = (prefIdx + 1) % 3;
            else
                findRoute();
        }
        else if (ch == ' ')
        {
            if (findField == 2)
                prefIdx = (prefIdx + 1) % 3;
        }
        return true;
    }

    void findRoute()
    {
        if (fromID < 0 || toID < 0)
        {
            setStatus("Choose a source and a destination first.", 2);
            return;
        }
        result = RouteFinder::findRoute(graph, fromID, toID, prefName(prefIdx));
        hasResult = true;
        exploreFrom = fromID;
        if (result.found)
            setStatus("Route found in " + to_string(result.path.size()) + " stops.", 1);
        else
            setStatus("No route between these cities.", 3);
    }

    bool handleExplore(int ch)
    {
        if (ch == '\n' || ch == '\r' || ch == KEY_ENTER)
        {
            int id = exploreFrom;
            if (pickCity("Start city", id))
            {
                exploreFrom = id;
                runExplore();
            }
        }
        else if (ch == 'b')
        {
            exploreDFS = false;
            runExplore();
        }
        else if (ch == 'd')
        {
            exploreDFS = true;
            runExplore();
        }
        else if (ch == KEY_UP)
            exploreScroll = max(0, exploreScroll - 1);
        else if (ch == KEY_DOWN)
            exploreScroll++;
        return true;
    }

    void runExplore()
    {
        exploreOrder.clear();
        exploreScroll = 0;
        if (exploreFrom < 0)
            return;
        exploreOrder = exploreDFS ? graph.DFS(exploreFrom) : graph.BFS(exploreFrom);
        setStatus((exploreDFS ? "DFS" : "BFS") + string(" visited ") +
                      to_string(exploreOrder.size()) + " cities.",
                  1);
    }

    bool handleHistory(int ch)
    {
        if (ch == KEY_UP || ch == 'k')
            histSel = max(0, histSel - 1);
        else if (ch == KEY_DOWN || ch == 'j')
            histSel = min(max(0, (int)history.size() - 1), histSel + 1);
        else if (ch == 'c')
        {
            if (confirm("Clear all travel history?"))
            {
                history.clear();
                histSel = 0;
                setStatus("History cleared.", 2);
            }
        }
        return true;
    }
};

int main()
{
    Tui app;
    app.run();
    return 0;
}
