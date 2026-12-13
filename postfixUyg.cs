using System;

namespace VeriYapilari.Postfix;

internal static class Program
{
    private static void ExpectValue(string text, int expected)
    {
        if (!PostfixEvaluator.TryEvaluate(text, out int actual, out _) || actual != expected)
            throw new InvalidOperationException($"'{text}': beklenen {expected}, alınan {actual}");
    }

    private static void ExpectError(string text, string part)
    {
        if (PostfixEvaluator.TryEvaluate(text, out _, out string error) ||
            !error.Contains(part, StringComparison.Ordinal))
            throw new InvalidOperationException($"'{text}': beklenen hata bulunamadı ({part}).");
    }

    private static void RunTests()
    {
        ExpectValue("8 4 -", 4);
        ExpectValue("8 4 /", 2);
        ExpectValue("4 2 / 1 - 2 3 * + 2 *", 14);
        ExpectValue(" -12    5 + ", -7);
        ExpectValue("-7 2 /", -3);
        ExpectError("", "boş");
        ExpectError("8 -", "iki işlenen");
        ExpectError("8 4", "birden fazla");
        ExpectError("8 0 /", "Sıfıra");
        ExpectError("8 4 ^", "Geçersiz");
        ExpectError("2147483647 1 +", "aralığının dışında");
        ExpectError("-2147483648 -1 /", "aralığının dışında");
        Console.WriteLine("OK: 12 postfix testi");
    }

    private static int Main(string[] args)
    {
        if (args.Length == 1 && args[0] == "--test")
        {
            RunTests();
            return 0;
        }

        string expression = args.Length == 0 ? "4 2 / 1 - 2 3 * + 2 *" : string.Join(" ", args);
        if (!PostfixEvaluator.TryEvaluate(expression, out int value, out string error))
        {
            Console.Error.WriteLine(error);
            return 1;
        }

        Console.WriteLine($"{expression} = {value}");
        return 0;
    }
}
