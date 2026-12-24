# CSV Sales Reporter

A dependency-free Python CLI for validating sales records, aggregating revenue by product, and writing a summary. The sample is fictional.

## Run
```sh
python3 report.py sample.csv report.csv
python3 -m unittest -v
```

Input columns: `product,quantity,unit_price`. Invalid rows are skipped and logged; exact duplicate transactions are not deduplicated because identical purchases may be legitimate. Monetary values use Decimal, not binary floating point. The output is a product-level summary and excludes taxes and refunds.
