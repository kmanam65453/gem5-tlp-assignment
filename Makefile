.PHONY: all build test clean package help

all: build

build:
	@echo "Building DAXPY multi-threaded kernel..."
	cd code && $(MAKE)
	@echo "✓ Build complete!"

test: build
	@echo "Running multi-threaded tests..."
	cd code && $(MAKE) test
	@echo "✓ Tests complete!"

clean:
	cd code && $(MAKE) clean
	@echo "✓ Cleaned build artifacts"

package:
	@echo "Creating submission package..."
	tar -czf gem5_assignment6_submission.tar.gz \
		code/ configs/ analysis/ docs/ \
		SUBMISSION.md Makefile README.md 2>/dev/null || true
	@echo "✓ Created: gem5_assignment6_submission.tar.gz"
	@ls -lh gem5_assignment6_submission.tar.gz

help:
	@echo "Available targets:"
	@echo "  make build   - Compile the DAXPY kernel"
	@echo "  make test    - Run tests with different thread counts"
	@echo "  make package - Create submission tarball"
	@echo "  make clean   - Remove build artifacts"
