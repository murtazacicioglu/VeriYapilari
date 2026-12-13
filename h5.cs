using System;
using System.Collections.Generic;
using System.Globalization;

namespace VeriYapilari.Postfix;

public static class PostfixEvaluator
{
    // Her simge en fazla bir kez işlenir: O(n) zaman, O(n) ek alan.
    public static bool TryEvaluate(string expression, out int result, out string error)
    {
        result = 0;
        error = "";
        var stack = new Stack<int>();
        foreach (string token in expression.Split((char[]?)null, StringSplitOptions.RemoveEmptyEntries))
        {
            if (int.TryParse(token, NumberStyles.AllowLeadingSign, CultureInfo.InvariantCulture, out int operand))
            {
                stack.Push(operand);
                continue;
            }

            if (token is not ("+" or "-" or "*" or "/"))
            {
                error = $"Geçersiz simge veya 32 bit aralığı dışında sayı: {token}";
                return false;
            }

            if (stack.Count < 2)
            {
                error = $"'{token}' için iki işlenen gerekli.";
                return false;
            }

            // LIFO: önce sağ, sonra sol işlenen çıkar.
            int right = stack.Pop();
            int left = stack.Pop();
            if (token == "/" && right == 0)
            {
                error = "Sıfıra bölme yapılamaz.";
                return false;
            }

            try
            {
                stack.Push(checked(token switch
                {
                    "+" => left + right,
                    "-" => left - right,
                    "*" => left * right,
                    "/" => left / right,
                    _ => throw new InvalidOperationException()
                }));
            }
            catch (OverflowException)
            {
                error = "Sonuç 32 bit tamsayı aralığının dışında.";
                return false;
            }
        }

        if (stack.Count != 1)
        {
            error = stack.Count == 0 ? "İfade boş." : "İfade sonunda birden fazla değer kaldı.";
            return false;
        }

        result = stack.Pop();
        return true;
    }
}
