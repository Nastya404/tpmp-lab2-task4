# Test Report — Task 4 (SOFTWARE, file processing, variant 22)

## Author
Yarmolik Anastasia, group 11

## Input data
10 software records in data/input.txt (semicolon-separated format).

## Test 1: Reading file

| Check | Expected | Actual | Passed |
|---|---|---|---|
| Records read | 10 | 10 | Yes |
| All fields parsed | Correct names, prices, years | Correct | Yes |

## Test 2: Filter (price > 200 and support > 3 years)

| Software | Price | Support | Expected | Actual | Passed |
|---|---|---|---|---|---|
| Photoshop | 350.00 | 5 | Included | Included | Yes |
| Notepad++ | 0.00 | 0 | Excluded | Excluded | Yes |
| Windows11 | 450.00 | 10 | Included | Included | Yes |
| VSCode | 0.00 | 0 | Excluded | Excluded | Yes |
| Office365 | 299.99 | 5 | Included | Included | Yes |
| Kaspersky | 150.00 | 1 | Excluded (price<200) | Excluded | Yes |
| IntelliJ | 250.00 | 4 | Included | Included | Yes |
| Sublime | 80.00 | 2 | Excluded (both) | Excluded | Yes |
| AutoCAD | 500.00 | 5 | Included | Included | Yes |
| WinRAR | 29.99 | 10 | Excluded (price<200) | Excluded | Yes |

Total filtered: 5 records.

## Test 3: Output file

| Check | Expected | Actual | Passed |
|---|---|---|---|
| File created | data/output.txt exists | Exists | Yes |
| Records written | 5 | 5 | Yes |
| Format correct | Semicolon-separated | Correct | Yes |

## Test 4: Error handling

| Input | Expected | Actual | Passed |
|---|---|---|---|
| Missing file | Error message | "Error: cannot open file" | Yes |
| Invalid line format | Warning, line skipped | Warning printed | Yes |
| Negative price | Warning, line skipped | Warning printed | Yes |

## Conclusion

All tests passed. Program correctly reads, filters and writes software data.
