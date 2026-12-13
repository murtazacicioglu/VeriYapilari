using System;
using System.Collections.Generic;
using System.Linq;

namespace VeriYapilari.MaxHeap;

public readonly record struct Entry(int Id, int Priority);

public sealed class BinaryMaxHeap
{
    private readonly List<Entry> items = new();
    public int Count => items.Count;

    public void Enqueue(Entry entry)
    {
        items.Add(entry);
        int index = items.Count - 1;
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (items[parent].Priority >= items[index].Priority) break;
            Swap(parent, index);
            index = parent;
        }
    }

    public bool TryPeek(out Entry entry)
    {
        if (items.Count == 0)
        {
            entry = default;
            return false;
        }
        entry = items[0];
        return true;
    }

    public bool TryDequeue(out Entry entry)
    {
        if (!TryPeek(out entry)) return false;
        int last = items.Count - 1;
        if (last > 0) items[0] = items[last];
        items.RemoveAt(last);
        int index = 0;
        // İç düğümler: index < Count / 2. Böylece sol çocuk kesinlikle vardır.
        while (index < items.Count / 2)
        {
            int left = 2 * index + 1;
            int right = left + 1;
            int larger = right < items.Count && items[right].Priority > items[left].Priority ? right : left;
            if (items[index].Priority >= items[larger].Priority) break;
            Swap(index, larger);
            index = larger;
        }
        return true;
    }

    private void Swap(int a, int b)
    {
        // Sadece önceliği değil, kimlik ve önceliği taşıyan kaydı değiştir.
        (items[a], items[b]) = (items[b], items[a]);
    }
}

internal static class Program
{
    private static void Check(bool condition, string message)
    {
        if (!condition) throw new InvalidOperationException(message);
    }

    private static void RunTests()
    {
        var heap = new BinaryMaxHeap();
        Check(!heap.TryPeek(out _) && !heap.TryDequeue(out _) && heap.Count == 0, "Boş heap");

        var a = new Entry(11, 10);
        var b = new Entry(22, 90);
        heap.Enqueue(a);
        heap.Enqueue(b);
        Check(heap.TryPeek(out var peek) && peek == b && heap.Count == 2, "Kimlik-öncelik eşleşmesi");
        Check(heap.TryDequeue(out var first) && first == b &&
              heap.TryDequeue(out var last) && last == a && heap.Count == 0, "Tek düğüme düşme ve boşalma");

        foreach (var item in new[] { new Entry(1, 100), new Entry(2, 70), new Entry(3, 90), new Entry(4, 10) })
            heap.Enqueue(item);
        Check(heap.TryDequeue(out first) && first == new Entry(1, 100) &&
              heap.TryPeek(out peek) && peek == new Entry(3, 90), "Sağ çocuk daha büyükken doğru seçim");
        while (heap.TryDequeue(out _)) { }

        var random = new Random(2026);
        var reference = Enumerable.Range(1, 500).Select(id => new Entry(id, random.Next(-20, 21))).ToArray();
        foreach (var item in reference) heap.Enqueue(item);
        var unseen = reference.ToDictionary(item => item.Id, item => item.Priority);
        foreach (int expected in reference.Select(item => item.Priority).OrderByDescending(priority => priority))
            Check(heap.TryDequeue(out var item) && item.Priority == expected &&
                  unseen.Remove(item.Id, out int original) && item.Priority == original,
                  "Sıra, tekrar eden öncelikler veya kayıt bütünlüğü");
        Check(heap.Count == 0 && unseen.Count == 0 && !heap.TryDequeue(out _), "Tüm kayıtlar tam bir kez çıktı");
        Console.WriteLine("OK: max-heap sınır durumları ve 500 kayıtla karşılaştırma");
    }

    private static void Main(string[] args)
    {
        if (args.Length == 1 && args[0] == "--test")
        {
            RunTests();
            return;
        }

        var heap = new BinaryMaxHeap();
        foreach (var entry in new[] { new Entry(101, 10), new Entry(202, 90), new Entry(303, 70) })
            heap.Enqueue(entry);
        while (heap.TryDequeue(out var entry))
            Console.WriteLine($"Kimlik: {entry.Id}, öncelik: {entry.Priority}");
    }
}
