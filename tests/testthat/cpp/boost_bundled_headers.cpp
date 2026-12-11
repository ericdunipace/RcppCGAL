// Exercises the CGAL code paths that need Boost libraries BH does not ship
// (callable_traits and stl_interfaces). RcppCGAL bundles those under
// inst/include/boost, so this must compile with only RcppCGAL + BH.

// [[Rcpp::depends(RcppCGAL)]]
// [[Rcpp::depends(BH)]]
// [[Rcpp::plugins(cpp17)]]

#include <Rcpp.h>

#include <CGAL/Exact_predicates_inexact_constructions_kernel.h>
#include <CGAL/Constrained_Delaunay_triangulation_2.h>
#include <CGAL/Constrained_triangulation_plus_2.h> // -> boost/stl_interfaces
#include <CGAL/Mesh_3/Is_mesh_domain_field_3.h>    // -> boost/callable_traits
#include <CGAL/Mesh_cell_criteria_3.h>

#include <iterator>
#include <vector>

namespace {

typedef CGAL::Exact_predicates_inexact_constructions_kernel K;
typedef CGAL::Constrained_Delaunay_triangulation_2<K, CGAL::Default,
                                                   CGAL::Exact_predicates_tag> CDT;
typedef CGAL::Constrained_triangulation_plus_2<CDT> CDTP;

// Minimal stand-in for a Mesh_3 triangulation: Is_mesh_domain_field_3 only
// looks at these nested types.
struct Fake_tr {
  typedef double FT;
  typedef K::Point_3 Bare_point;
  struct Vertex { typedef int Index; };
};

struct Good_field {
  double operator()(const K::Point_3&, int, int) const { return 1.0; }
};
struct Bad_field {};

} // namespace

// [[Rcpp::export]]
Rcpp::List boost_bundled_headers_test() {
  // stl_interfaces: Vertex_it / Subconstraint_iterator are built on
  // boost::stl_interfaces::iterator_interface.
  CDTP cdt;
  std::vector<K::Point_2> pts = {
    K::Point_2(0, 0), K::Point_2(1, 0), K::Point_2(1, 1), K::Point_2(0, 1)
  };
  CDTP::Constraint_id cid = cdt.insert_constraint(pts.begin(), pts.end(), true);
  auto vic = cdt.vertices_in_constraint(cid);
  int n_vic = static_cast<int>(std::distance(vic.begin(), vic.end()));
  int n_sub = static_cast<int>(std::distance(cdt.subconstraints_begin(),
                                             cdt.subconstraints_end()));

  // callable_traits: Is_mesh_domain_field_3 uses is_invocable_r.
  bool good = CGAL::Mesh_3::Is_mesh_domain_field_3<Fake_tr, Good_field>::value;
  bool bad  = CGAL::Mesh_3::Is_mesh_domain_field_3<Fake_tr, Bad_field>::value;

  return Rcpp::List::create(
    Rcpp::Named("vertices_in_constraint") = n_vic,
    Rcpp::Named("subconstraints") = n_sub,
    Rcpp::Named("good_field") = good,
    Rcpp::Named("bad_field") = bad
  );
}
