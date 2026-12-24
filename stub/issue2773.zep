namespace Stub;

/**
 * A char, a literal or a `char` variable, compares with a string, such as a
 * string offset, as that 1-character string, and with any other value as
 * its byte. A string literal compares with any value as PHP does.
 *
 * @see https://github.com/zephir-lang/zephir/issues/2773
 */
class Issue2773
{
    public reached = false;

    public function isAbsolutePath(string path) -> bool
    {
        return strlen(path) >= 1 && path[0] == '/';
    }

    public function isRelativePath(string path) -> bool
    {
        return strlen(path) >= 1 && path[0] != '/';
    }

    public function startsWithSlash(var s) -> bool
    {
        return '/' == s[0];
    }

    public function startsWithLowercase(var s) -> bool
    {
        return s[0] >= 'a' && s[0] <= 'z';
    }

    public function startsWithSlashIdentical(var s) -> bool
    {
        return s[0] === '/';
    }

    public function firstKind(var s) -> string
    {
        switch s[0] {
            case '/':
                return "slash";

            case '.':
                return "dot";
        }

        return "other";
    }

    public function countA(var s) -> int
    {
        var c;
        int count = 0;

        for c in s {
            if c == 'a' {
                let count++;
            }
        }

        return count;
    }

    public function countAInString(string s) -> int
    {
        var c;
        int count = 0;

        for c in s {
            if c == 'a' {
                let count++;
            }
        }

        return count;
    }

    public function charactersOfString(string s) -> array
    {
        var k, c;
        array characters = [];

        for k, c in s {
            let characters[k] = c;
        }

        return characters;
    }

    public function reversedBytes(string s) -> array
    {
        char ch;
        array bytes = [];

        for ch in reverse s {
            let bytes[] = (int) ch;
        }

        return bytes;
    }

    public function reversedKeys(string s) -> array
    {
        int k;
        char ch;
        array keys = [];

        for k, ch in reverse s {
            let keys[] = k;
        }

        return keys;
    }

    public function firstEqualsCharVariables(var s) -> array
    {
        char ch = '/';
        uchar uch = '/';

        return [s[0] == ch, ch == s[0], s[0] == uch, uch == s[0]];
    }

    public function stringComparedWithChar(string s) -> array
    {
        return [s == 'a', 'a' == s, s < 'b', 'b' > s];
    }

    public function charComparedWithNumbers(char ch) -> array
    {
        double d = 97.0;

        return ['a' == ch, 97 == ch, d == ch, ch == d];
    }

    public function isPlus(var type) -> bool
    {
        return type == '+';
    }

    public function equalsTen(var x) -> bool
    {
        return x == "10";
    }

    public function notEqualsTen(var x) -> bool
    {
        return x != "10";
    }

    public function equalsTenThenContinue(var x) -> bool
    {
        bool equal;

        let equal = x == "10";
        let this->reached = true;

        return equal;
    }

    public function lessThanB(var x) -> bool
    {
        return x < "b";
    }

    public function stringLessThanB(string s) -> bool
    {
        return s < "b";
    }
}
