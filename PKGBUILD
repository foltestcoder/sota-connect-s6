pkgname=sota-connect-s6
pkgver=1.8.11
pkgrel=1
pkgdesc='s6 service for the Sota Connect KittenCore daemon'
arch=(x86_64)
license=(GPL-3.0-only)
depends=('sotavpn=1.8.11+1892' 's6-rc' 'bubblewrap' 'util-linux' 'coreutils')
makedepends=('libseccomp')
source=(type run finish filter.c)
build() {
    cc -O2 -Wall -Wextra "$srcdir/filter.c" -lseccomp -o make-filter
    ./make-filter > filter.bpf
}
package() {
    local svc="$pkgdir/etc/s6/sv/sota-connect"
    install -Dm644 type "$svc/type"
    install -m755 run finish "$svc/"
    install -Dm644 filter.bpf "$pkgdir/usr/share/sota-connect-s6/filter.bpf"
}
sha256sums=('d0001a150b83f68f09004c5059045cb76a3f064eed4d42ce072bc3722c118006'
            '9b0357f7cdc7db8e405c89b7dda89ac05feda5b71d29e2a61be75f3806eeb4ed'
            '15a4566879ab377271d676f7bcf9bf28235f33a54926f25b527af9fdffcd3ba8'
            '967b68b20f1ddea1f03fadd4ed06700eb2112d446b2bdfc890f072d85fc9fbcb')
