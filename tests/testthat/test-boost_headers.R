# BH does not ship every Boost library CGAL includes. RcppCGAL bundles the
# missing header-only ones under include/boost so that
# `LinkingTo: RcppCGAL, BH` is enough without a system Boost
# (e.g. CRAN's musl check machine).

# Headers CGAL includes that are knowingly not covered: they belong to
# Boost.Serialization, a compiled library, used only by the ETHZ random-forest
# classifier, which needs a system Boost regardless.
known_unresolvable <- c(
  "boost/ptr_container/serialize_ptr_vector.hpp",
  "boost/serialization/scoped_ptr.hpp"
)

test_that("bundled boost headers are installed", {
  inc <- system.file("include", package = "RcppCGAL")
  expect_true(file.exists(file.path(inc, "boost", "callable_traits", "is_invocable.hpp")))
  expect_true(file.exists(file.path(inc, "boost", "stl_interfaces", "iterator_interface.hpp")))
  expect_true(file.exists(file.path(inc, "boost", "LICENSE_1_0.txt")))
})

test_that("every boost header CGAL includes resolves to RcppCGAL or BH", {
  skip_if_not_installed("BH")
  skip_if_not(RcppCGAL::cgal_is_installed())

  inc <- system.file("include", package = "RcppCGAL")
  bh_inc <- system.file("include", package = "BH")

  files <- list.files(file.path(inc, "CGAL"), recursive = TRUE, full.names = TRUE,
                      pattern = "\\.(h|hpp)$")
  pat <- "^\\s*#\\s*include\\s*<(boost/[^>]+)>"
  hdrs <- unique(unlist(lapply(files, function(f) {
    l <- grep(pat, readLines(f, warn = FALSE), value = TRUE, perl = TRUE)
    sub(paste0(pat, ".*"), "\\1", l, perl = TRUE)
  })))
  expect_gt(length(hdrs), 0)

  found <- file.exists(file.path(inc, hdrs)) | file.exists(file.path(bh_inc, hdrs))
  missing <- setdiff(hdrs[!found], known_unresolvable)
  expect_identical(missing, character(0))
})

test_that("CGAL code needing callable_traits/stl_interfaces compiles with BH only", {
  skip_on_cran()
  skip_if_not_installed("BH")
  skip_if_not(RcppCGAL::cgal_is_installed())

  env <- new.env()
  Rcpp::sourceCpp(test_path("cpp", "boost_bundled_headers.cpp"), env = env)
  res <- env$boost_bundled_headers_test()

  expect_identical(res$vertices_in_constraint, 5L) # closed polyline: 4 + repeat
  expect_identical(res$subconstraints, 4L)
  expect_true(res$good_field)
  expect_false(res$bad_field)
})
