FROM debian:bookworm-slim

RUN apt-get update \
	&& apt-get install -y --no-install-recommends \
		binutils-i686-linux-gnu \
		gcc-i686-linux-gnu \
		grub-common \
		grub-pc-bin \
		make \
		mtools \
		xorriso \
	&& rm -rf /var/lib/apt/lists/*

WORKDIR /src

COPY . .

ARG PROFILE=x86-grub
ENV PROFILE=${PROFILE}
ENV CROSS_COMPILE=i686-linux-gnu-

CMD ["sh", "-c", "make package PROFILE=\"$PROFILE\" CROSS_COMPILE=\"$CROSS_COMPILE\""]
