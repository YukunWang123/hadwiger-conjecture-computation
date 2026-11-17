"""Adversarial certificate checks and exhaustive small colouring cross-check."""
import copy
import itertools
import unittest
from verify import check_model, colourable, decode

class VerifierTests(unittest.TestCase):
    def setUp(self):
        self.complete = [set(range(7)) - {v} for v in range(7)]
        self.model = [[v] for v in range(7)]

    def test_positive(self):
        check_model(self.complete, self.model)

    def test_bad_models(self):
        bad = [self.model[:-1], [[]] + self.model[1:], [[7]] + self.model[1:],
               [[0, 0]] + self.model[1:], [[1]] + self.model[1:]]
        for model in bad:
            with self.assertRaises(ValueError):
                check_model(self.complete, model)
        g = copy.deepcopy(self.complete)
        g[0].remove(1)
        g[1].remove(0)
        with self.assertRaises(ValueError):
            check_model(g, self.model)
        g = copy.deepcopy(self.complete) + [set()]
        with self.assertRaises(ValueError):
            check_model(g, [[0, 7]] + self.model[1:])

    def test_bad_graph6(self):
        for row in ('', 'L', 'L\x20', '~', '@@', 'A@'):
            with self.assertRaises(ValueError):
                decode(row)

    def test_all_labelled_graphs_on_five_vertices(self):
        pairs = list(itertools.combinations(range(5), 2))
        for mask in range(1 << len(pairs)):
            g = [set() for _ in range(5)]
            edges = [p for i, p in enumerate(pairs) if mask & (1 << i)]
            for u, v in edges:
                g[u].add(v)
                g[v].add(u)
            for k in range(1, 6):
                brute = any(all(c[u] != c[v] for u, v in edges)
                            for c in itertools.product(range(k), repeat=5))
                self.assertEqual(colourable(g, k), brute)

if __name__ == '__main__':
    unittest.main()
