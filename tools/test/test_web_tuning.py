import math
import sys
import unittest
from html.parser import HTMLParser
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tanpura-web"))
from server import first_string_hz, swara_ratio


class JawariDefaultsParser(HTMLParser):
    def __init__(self):
        super().__init__()
        self.jawari_values = []
        self.first_values = []
        self.in_first_select = False

    def handle_starttag(self, tag, attrs):
        attributes = dict(attrs)
        if tag == "input" and attributes.get("name") == "jawari":
            self.jawari_values.append(attributes.get("value"))
        elif tag == "select":
            self.in_first_select = attributes.get("name") == "first"
        elif tag == "option" and self.in_first_select and "selected" in attributes:
            self.first_values.append(attributes.get("value"))

    def handle_endtag(self, tag):
        if tag == "select":
            self.in_first_select = False


class CustomWebTuningTests(unittest.TestCase):
    def test_all_requested_swara_ratios(self):
        ratios = (0.500, 0.527, 0.562, 0.593, 0.625, 0.667, 0.703, 0.750, 0.790,
                  0.833, 0.889, 0.949, 1.000, 1.053, 1.125, 1.185, 1.250, 1.333)
        for swara, value in enumerate(ratios):
            with self.subTest(swara=swara):
                self.assertTrue(math.isclose(swara_ratio(swara), value / 0.5, rel_tol=1e-12))

    def test_octave_and_first_string_register(self):
        self.assertEqual(swara_ratio(12), 2)
        self.assertTrue(math.isclose(first_string_hz(440, 2), 440 * 0.562, rel_tol=1e-12))
        self.assertTrue(math.isclose(first_string_hz(440, 7), 440 * 0.750, rel_tol=1e-12))
        self.assertTrue(math.isclose(first_string_hz(440, 12), 440, rel_tol=1e-12))

    def test_invalid_swara_is_rejected(self):
        with self.assertRaises(ValueError):
            swara_ratio(18)

    def test_tanpura_default_notes_and_jawari(self):
        html_path = Path(__file__).resolve().parents[1] / "tanpura-web" / "index.html"
        parser = JawariDefaultsParser()
        parser.feed(html_path.read_text(encoding="utf-8"))
        self.assertEqual(parser.first_values, ["11", "7"])
        self.assertEqual(parser.jawari_values, ["1", "6"])


if __name__ == "__main__":
    unittest.main()
