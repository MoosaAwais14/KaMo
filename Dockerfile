FROM debian:bookworm-slim AS toolchain

ARG PROFILE

COPY config/profiles/ /etc/kamo/profiles/
COPY docker/install-toolchain.sh /usr/local/bin/install-toolchain.sh

RUN sh /usr/local/bin/install-toolchain.sh "$PROFILE"

FROM debian:bookworm-slim

ARG PROFILE

COPY config/profiles/ /etc/kamo/profiles/
COPY docker/install-runtime.sh /usr/local/bin/install-runtime.sh
COPY docker/profile-entrypoint.sh /usr/local/bin/profile-entrypoint.sh

RUN sh /usr/local/bin/install-runtime.sh "$PROFILE"

COPY --from=toolchain /opt/cross /opt/cross

ENV PATH=/opt/cross/bin:${PATH}
ENV PROFILE=${PROFILE}

WORKDIR /src

COPY . .

ENTRYPOINT ["sh", "/usr/local/bin/profile-entrypoint.sh"]
CMD ["make", "package"]
