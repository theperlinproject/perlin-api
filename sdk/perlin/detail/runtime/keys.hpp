#pragma once

namespace perlin {
    enum class Key : int {
        None = 0,
        A = 'A',
        B,
        C,
        D,
        E,
        F,
        G,
        H,
        I,
        J,
        K,
        L,
        M,
        N,
        O,
        P,
        Q,
        R,
        S,
        T,
        U,
        V,
        W,
        X,
        Y,
        Z,
        Num0 = '0',
        Num1,
        Num2,
        Num3,
        Num4,
        Num5,
        Num6,
        Num7,
        Num8,
        Num9,
        F1 = 0x70,
        F2,
        F3,
        F4,
        F5,
        F6,
        F7,
        F8,
        F9,
        F10,
        F11,
        F12,
        Space = 0x20,
        Tab = 0x09,
        Enter = 0x0D,
        Escape = 0x1B,
        Backspace = 0x08,
        Shift = 0x10,
        Control = 0x11,
        Alt = 0x12,
        Left = 0x25,
        Up,
        Right,
        Down,
        Home = 0x24,
        End = 0x23,
        PageUp = 0x21,
        PageDown = 0x22,
        Delete = 0x2E,
        MouseMiddle = 1000,
        MouseLeft,
        MouseRight,
    };

    inline std::string key_id(Key key) {
        const int k = static_cast<int>(key);
        if (k >= 'A' && k <= 'Z')
            return std::string("key.keyboard.") + static_cast<char>(k - 'A' + 'a');
        if (k >= '0' && k <= '9')
            return std::string("key.keyboard.") + static_cast<char>(k);
        if (k >= 0x70 && k <= 0x7B)
            return "key.keyboard.f" + std::to_string(k - 0x70 + 1);
        switch (key) {
        case Key::Space:
            return "key.keyboard.space";
        case Key::Tab:
            return "key.keyboard.tab";
        case Key::Enter:
            return "key.keyboard.enter";
        case Key::Shift:
            return "key.keyboard.shift";
        case Key::Control:
            return "key.keyboard.control";
        case Key::Alt:
            return "key.keyboard.alt";
        case Key::Left:
            return "key.keyboard.left";
        case Key::Up:
            return "key.keyboard.up";
        case Key::Right:
            return "key.keyboard.right";
        case Key::Down:
            return "key.keyboard.down";
        case Key::Home:
            return "key.keyboard.home";
        case Key::End:
            return "key.keyboard.end";
        case Key::PageUp:
            return "key.keyboard.page.up";
        case Key::PageDown:
            return "key.keyboard.page.down";
        case Key::Delete:
            return "key.keyboard.delete";
        case Key::MouseMiddle:
            return "key.mouse.middle";
        case Key::MouseLeft:
            return "key.mouse.left";
        case Key::MouseRight:
            return "key.mouse.right";
        default:
            return {};
        }
    }
}
