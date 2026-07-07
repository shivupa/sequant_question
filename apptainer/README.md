# product_refav_mwe — Apptainer reproducers

Three images that run the SeQuant product-form `ref_av` MWE on different
toolchains (SeQuant pinned to commit `97dd0c62`).

## Build

```sh
# Arch + gcc 16
apptainer build --fakeroot product_refav_mwe.sif product_refav_mwe.def

# Ubuntu 24.04 + gcc 14
apptainer build --fakeroot product_refav_mwe_ubuntu_gcc14.sif product_refav_mwe_ubuntu_gcc14.def

# Ubuntu 26.04 + gcc 16
apptainer build --fakeroot product_refav_mwe_ubuntu_gcc16.sif product_refav_mwe_ubuntu_gcc16.def
```

## Run

```sh
./product_refav_mwe.sif                # H1 (default)
./product_refav_mwe.sif --control-h2   # H2
```

## Result

| Case                | Arch / gcc-16       | Ubuntu 26.04 / gcc-16 | Ubuntu 24.04 / gcc-14 |
|---------------------|---------------------|-----------------------|-----------------------|
| H1 (default)        | aborts, rc 139      | aborts, rc 139        | completes, rc 0       |
| H2 (`--control-h2`) | aborts, rc 139      | aborts, rc 139        | completes, rc 0       |

