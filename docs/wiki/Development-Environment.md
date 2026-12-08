# Development Environment

```bash
sudo apt update
sudo apt install -y git build-essential cmake pkg-config libpqxx-dev shellcheck
# Docker Engine: https://docs.docker.com/engine/install/ubuntu/
sudo usermod -aG docker "$USER"   # log out / in afterwards
docker run --rm hello-world
```

Versions used: Ubuntu 24.04, g++ 13, CMake 3.28, libpqxx 7.8, Docker 2x.x (fill in yours: `docker --version`).
