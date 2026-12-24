import argparse
import csv
from collections import defaultdict
from decimal import Decimal, InvalidOperation
from pathlib import Path

def summarize(source):
    totals = defaultdict(lambda: [0, Decimal("0.00")])
    errors = []
    reader = csv.DictReader(source)
    if not {"product", "quantity", "unit_price"}.issubset(reader.fieldnames or []):
        raise ValueError("Expected product,quantity,unit_price columns")
    for number, row in enumerate(reader, 2):
        try:
            product = (row["product"] or "").strip()
            quantity = int(row["quantity"])
            price = Decimal(row["unit_price"])
            if not product or quantity <= 0 or not price.is_finite() or price < 0:
                raise ValueError("invalid product, quantity or price")
            price = price.quantize(Decimal("0.01"))
            totals[product][0] += quantity
            totals[product][1] += quantity * price
        except (ValueError, TypeError, InvalidOperation):
            errors.append(f"Row {number}: invalid data")
    return sorted(totals.items()), errors

def main():
    parser = argparse.ArgumentParser(description="Summarize sales CSV by product")
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    if args.input.resolve() == args.output.resolve():
        parser.error("input and output must be different files")
    try:
        with args.input.open(encoding="utf-8-sig", newline="") as source:
            rows, errors = summarize(source)
        with args.output.open("w", encoding="utf-8", newline="") as target:
            writer = csv.writer(target)
            writer.writerow(["product", "units", "revenue"])
            writer.writerows((name, values[0], f"{values[1]:.2f}") for name, values in rows)
    except (OSError, ValueError) as exc:
        parser.error(str(exc))
    print(f"Revenue: {sum((v[1] for _, v in rows), Decimal('0.00')):.2f}")
    for error in errors:
        print(error)

if __name__ == "__main__":
    main()
