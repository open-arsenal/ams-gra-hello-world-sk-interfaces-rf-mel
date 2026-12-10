# All build args — defined once at the top.
# CI overrides BUILDER_PREFIX/BUILDER_TAG to pull cached builder from registry.
ARG BUILD_IMAGE=quay.io/almalinuxorg/almalinux:10.2-20261114
ARG RUNTIME_IMAGE=quay.io/almalinuxorg/10-micro:10.2-20261114
ARG DEV_BASE_IMAGE=dev
ARG BASE_BUILDER_IMAGE=
ARG BUILDER_PREFIX=
ARG BUILDER_TAG=

# ---- Dev / Base Tools ----
FROM ${BUILD_IMAGE} AS dev

RUN dnf install -y epel-release \
    && dnf install -y gcc-c++ make cmake git cppcheck boost-devel \
    && dnf clean all

# ---- Dependencies ----
FROM ${DEV_BASE_IMAGE} AS deps
ARG CI_SERVER_FQDN=gitlab.com
ARG HELLO_WORLD_SK_NAMESPACE=open-arsenal/ams-gra/hello-world-sk
ARG AMS_VITA_REPO=https://${CI_SERVER_FQDN}/${HELLO_WORLD_SK_NAMESPACE}/libraries/ams-vita.git
ARG AMS_VITA_REF=v2026.11.01
ARG AMS_MATH_REPO=https://${CI_SERVER_FQDN}/${HELLO_WORLD_SK_NAMESPACE}/libraries/ams-math.git
ARG AMS_MATH_REF=v2026.11.01
WORKDIR /build

RUN rm -rf /build/ams-vita /build/ams-math \
    && mkdir -p /build/ams-vita /build/ams-math \
    && git -C /build/ams-vita init --initial-branch=main \
    && git -C /build/ams-vita remote add origin "${AMS_VITA_REPO}" \
    && git -C /build/ams-vita fetch --depth 1 origin "${AMS_VITA_REF}" \
    && git -C /build/ams-vita checkout --detach FETCH_HEAD \
    && rm -rf /build/ams-vita/.git \
    && git -C /build/ams-math init --initial-branch=main \
    && git -C /build/ams-math remote add origin "${AMS_MATH_REPO}" \
    && git -C /build/ams-math fetch --depth 1 origin "${AMS_MATH_REF}" \
    && git -C /build/ams-math checkout --detach FETCH_HEAD \
    && rm -rf /build/ams-math/.git

# ---- Builder Base (Resolves to pre-compiled base or compiled deps) ----
FROM ${BASE_BUILDER_IMAGE:-deps} AS builder-base

# ---- Builder ----
FROM builder-base AS builder
WORKDIR /build

COPY . .

RUN make gate

# ---- Builder Cache ----
FROM ${BUILDER_PREFIX}builder${BUILDER_TAG} AS builder-cache

# ---- Runtime ----
FROM ${RUNTIME_IMAGE} AS runtime

COPY --from=builder-cache /build/include/ /usr/local/include/
