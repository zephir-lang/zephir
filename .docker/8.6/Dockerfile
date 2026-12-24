FROM composer:latest AS composer
FROM php:8.6-fpm

RUN CPU_CORES="$(getconf _NPROCESSORS_ONLN)";
ENV MAKEFLAGS="-j${CPU_CORES}"

RUN apt update -y && apt install -y \
    wget \
    zip \
    git \
    apt-utils \
    sudo \
    libicu-dev \
    libgmp-dev \
    libzip-dev

# The PHP 8.6 images ship neither PEAR (so no `pecl`) nor mbstring.
RUN curl --proto "=https" -fsSL "https://pecl.php.net/get/psr-1.2.0.tgz" | tar xz -C /tmp && \
    (cd /tmp/psr-1.2.0 && phpize && ./configure && make && make install) && \
    rm -rf /tmp/psr-1.2.0

RUN docker-php-ext-configure mbstring --disable-mbregex && \
    docker-php-ext-install zip gmp intl mysqli mbstring && \
    docker-php-ext-enable psr

COPY --from=composer /usr/bin/composer /usr/local/bin/composer
# Bash script with helper aliases
COPY ./.bashrc /root/.bashrc

CMD ["php-fpm"]
