These Boost headers are bundled because CGAL includes them and the BH package
does not ship them. They are copied unmodified from Boost 1.90.0 (the version
of BH at the time):

- callable_traits.hpp, callable_traits/: https://github.com/boostorg/callable_traits (tag boost-1.90.0)
- stl_interfaces/: https://github.com/boostorg/stl_interfaces (tag boost-1.90.0)

License: Boost Software License 1.0 (LICENSE_1_0.txt). See inst/COPYRIGHTS.

Do not add other Boost libraries here unless BH lacks them. Drop these if BH
starts shipping them. The test tests/testthat/test-boost_headers.R checks that
every boost header CGAL includes is found in either this folder or BH.
