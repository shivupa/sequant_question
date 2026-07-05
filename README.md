# SeQuant not normal ordered `ref_av` MWE

multireference `SingleProduct` vacuum.

The failing expression is:

```cpp
auto H1 = h(p, q) * fcrex(p) * fannx(q);
auto E1 = sequant::mbpt::op::tensor::ref_av(H1);
```

```sh
cmake -S . -B build
cmake --build build -j
./build/product_refav_mwe
```

SeQuant's current upstream default branch is `master` to test some other tag/branch:
```sh
cmake -S . -B build-main -DSEQUANT_GIT_TAG=main
```
