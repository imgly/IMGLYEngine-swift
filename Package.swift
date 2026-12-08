// swift-tools-version:6.3.3
import PackageDescription

let package = Package(
  name: "IMGLYEngine",
  platforms: [.iOS(.v14), .macOS(.v12)],
  products: [
    .library(name: "IMGLYEngine", targets: ["IMGLYEngine"]),
  ],
  targets: [
    .binaryTarget(
      name: "IMGLYEngine",
      url: "https://cdn.img.ly/packages/imgly/cesdk-swift/1.88.0/IMGLYEngine-v1.88.0.xcframework.zip",
      checksum: "b72e45b8dce9086116e5e381f9695169ca1df6ef36d6d2d3dd6f08c1b5c5c7d1",
    ),
  ],
)
