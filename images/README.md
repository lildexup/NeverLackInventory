# Milestone 2 evidence

- [Build and test output](milestone2-testing.png) shows the C++20 build and seven functional checks.
- [Console run](milestone2-run.png) shows stock validation and inventory after reopening the program.

# Milestone 3 evidence

- [Build and run](milestone3-run.png) shows the successful Debug x64 rebuild and a product lookup after restart.
- [Feature execution](milestone3-features.png) shows actual console output for partial name search, low stock, and out-of-stock inventory.

# Milestone 4 evidence

## Final screenshots

A clean checkout of `072b60d` was rebuilt and tested on December 16. These full-page screenshots show a local browser view of output captured from MSBuild and the running C++ application. Gold text marks scripted inputs. The two panels show the menu after separate operations in one session.

- [Successful compilation](release-build.jpeg) shows the Release x64 rebuild with zero errors and warnings.
- [Program in use](release-run.jpeg) shows both name matches before a stock correction and the low-stock report after it.

## Earlier test excerpts

These images present captured Release x64 output from the clean checkout at `7b52f45`. The build path is shortened for privacy. The console excerpts include the scripted inputs and place related results side by side.

- [Build log](final-build.png) shows the compiler result with zero errors and zero warnings.
- [Search and low stock](final-features.png) shows both matches for `tApE` and the one item at the low-stock threshold after an update.
- [Save and restart](final-run.png) shows rejection of a negative input, the change from 8 to 2, and the saved quantity after relaunching.

See the [test cases and file recovery steps](../docs/Milestone4.md).
