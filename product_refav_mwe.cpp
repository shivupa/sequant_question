#include <SeQuant/core/context.hpp>
#include <SeQuant/core/expr.hpp>
#include <SeQuant/core/expressions/tensor.hpp>
#include <SeQuant/core/index.hpp>
#include <SeQuant/core/io/shorthands.hpp>
#include <SeQuant/core/op.hpp>
#include <SeQuant/core/tensor_canonicalizer.hpp>
#include <SeQuant/domain/mbpt/context.hpp>
#include <SeQuant/domain/mbpt/convention.hpp>
#include <SeQuant/domain/mbpt/op.hpp>
#include <SeQuant/domain/mbpt/op_registry.hpp>
#include <SeQuant/domain/mbpt/space_qns.hpp>
#include <SeQuant/domain/mbpt/vac_av.hpp>

#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <execinfo.h>
#include <iostream>
#include <memory>
#include <string>

using namespace sequant;
namespace t = sequant::mbpt::op::tensor;

namespace {

void segv_handler(int sig) {
  void* frames[64];
  const int n = backtrace(frames, 64);
  std::fprintf(stderr, "\nCaught signal %d; backtrace follows:\n", sig);
  backtrace_symbols_fd(frames, n, 2);
  std::_Exit(139);
}

void init_sequant() {
  set_locale();
  set_default_context(
      {.index_space_registry_shared_ptr = sequant::mbpt::make_mr_spaces(),
       .vacuum = Vacuum::SingleProduct,
       .metric = IndexSpaceMetric::Unit,
       .spbasis = SPBasis::Spinor,
       .first_dummy_index_ordinal = 100});

  TensorCanonicalizer::register_instance(
      std::make_shared<DefaultTensorCanonicalizer>());
  TensorCanonicalizer::set_cardinal_tensor_labels(
      mbpt::cardinal_tensor_labels());
  mbpt::set_default_mbpt_context(mbpt::Context(
      {.csv = mbpt::CSV::No, .op_registry_ptr = mbpt::make_legacy_registry()}));
}

ExprPtr h1(const std::wstring& p, const std::wstring& q) {
  return ex<Tensor>(L"h", bra{q}, ket{p}, Symmetry::Nonsymm,
                    BraKetSymmetry::Conjugate);
}

ExprPtr eri(const std::wstring& p, const std::wstring& q,
            const std::wstring& r, const std::wstring& s) {
  return ex<Tensor>(L"g", bra{p, r}, ket{q, s}, Symmetry::Nonsymm,
                    BraKetSymmetry::Conjugate, ColumnSymmetry::Symm);
}

ExprPtr e1_product_form(const std::wstring& p, const std::wstring& q) {
  return fcrex(p) * fannx(q);
}

ExprPtr e2_product_form(const std::wstring& p, const std::wstring& q,
                        const std::wstring& r, const std::wstring& s) {
  return fcrex(p) * fcrex(r) * fannx(s) * fannx(q);
}

}  // namespace

int main(int argc, char** argv) {
  std::signal(SIGSEGV, segv_handler);
  std::signal(SIGABRT, segv_handler);

  static sequant::detail::OpIdRegistrar op_id_registrar;
  init_sequant();

  const bool run_control = argc > 1 && std::string(argv[1]) == "--control-h2";

  std::wcout << L"SeQuant product-form ref_av MWE" << std::endl;

  if (run_control) {
    const auto H2 = ex<Constant>(rational{1, 2}) *
                    eri(L"p_5", L"p_6", L"p_7", L"p_8") *
                    e2_product_form(L"p_5", L"p_6", L"p_7", L"p_8");
    std::wcout << L"\nControl case: tensor::ref_av(H2) begins" << std::endl;
    std::wcout << to_latex(t::ref_av(H2)) << std::endl;
    std::wcout << L"Control case: tensor::ref_av(H2) completed" << std::endl;
    return 0;
  }

  const auto H1 = h1(L"p_1", L"p_2") * e1_product_form(L"p_1", L"p_2");
  std::wcout << L"\nFailing case: tensor::ref_av(H1) begins" << std::endl;
  std::wcout << to_latex(t::ref_av(H1)) << std::endl;
  std::wcout << L"Failing case: tensor::ref_av(H1) completed" << std::endl;

  return 0;
}
