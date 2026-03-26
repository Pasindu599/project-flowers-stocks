# Flowers Stocks Exchange

A simple C++ order matching engine that processes buy/sell orders for flower instruments (e.g. Rose, Lavender) and produces execution reports.

## Requirements

- g++ with C++17 support
- make

## Build

```bash
make
```

This compiles `main.cpp`, `Exchange.cpp`, and `OrderBookSide.cpp` into the `flowers_stocks` binary.

## Run

```bash
./flowers_stocks [input.csv] [output.csv]
```

Both arguments are optional and default to:
- **input:** `orders.csv`
- **output:** `execution_rep.csv`

### Examples

Run with default files:
```bash
./flowers_stocks
```

Run with custom files:
```bash
./flowers_stocks my_orders.csv my_reports.csv
```

Or use the Makefile shortcut (uses default files):
```bash
make run
```

## Input Format

The input CSV must have the following header and columns:

```
Client Order ID,Instrument,Side,Quantity,Price
AA001,Rose,1,100,55.0
BB002,Rose,2,100,50.0
```

| Column          | Description                        |
|-----------------|------------------------------------|
| Client Order ID | Unique identifier from the client  |
| Instrument      | Flower name (e.g. `Rose`)          |
| Side            | `1` = Buy, `2` = Sell              |
| Quantity        | Number of units                    |
| Price           | Limit price                        |

## Output Format

The output CSV contains execution reports:

```
orderId,clientOrderId,instrument,side,status,quantity,price,reason,timestamp
```

| Column        | Description                                          |
|---------------|------------------------------------------------------|
| orderId       | Exchange-assigned order ID                           |
| clientOrderId | Original client order ID                             |
| instrument    | Flower instrument                                    |
| side          | `1` = Buy, `2` = Sell                                |
| status        | `New`, `Fill`, `PFill`, or `Rejected`                |
| quantity      | Executed or remaining quantity                       |
| price         | Execution price                                      |
| reason        | Rejection reason (empty if not rejected)             |
| timestamp     | Time of execution                                    |

## Clean

Remove the compiled binary and object files:

```bash
make clean
```

## Project Structure

```
.
├── main.cpp            # Entry point: reads orders CSV, runs exchange, writes reports
├── Exchange.cpp/.h     # Core exchange logic and order matching
├── OrderBookSide.cpp/.h# Order book side (bid/ask) management
├── Order.h             # Order struct
├── ExecutionReport.h   # ExecutionReport struct and ExecutionStatus enum
├── Makefile            # Build system
└── orders.csv          # Sample input orders
```
