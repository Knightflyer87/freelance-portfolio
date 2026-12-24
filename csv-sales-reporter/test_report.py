import io
import unittest
from decimal import Decimal
from report import summarize

class SalesReportTests(unittest.TestCase):
    def test_aggregation_and_invalid_row(self):
        data = io.StringIO("product,quantity,unit_price\nPen,2,1.10\nPen,3,1.10\nBad,-1,3\n")
        rows, errors = summarize(data)
        self.assertEqual(rows, [("Pen", [5, Decimal("5.50")])])
        self.assertEqual(len(errors), 1)

    def test_invalid_header(self):
        with self.assertRaises(ValueError):
            summarize(io.StringIO("name,value\na,1"))

    def test_nan_price(self):
        rows, errors = summarize(io.StringIO("product,quantity,unit_price\nA,1,NaN\n"))
        self.assertEqual(rows, [])
        self.assertEqual(len(errors), 1)

if __name__ == "__main__":
    unittest.main()
