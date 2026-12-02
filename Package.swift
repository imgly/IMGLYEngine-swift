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
      url: "https://cdn.img.ly/packages/imgly/cesdk-swift/1.88.0-rc.1/IMGLYEngine-v1.88.0-rc.1.xcframework.zip",
      checksum: "6751a7e75df974ac8fa9ed0d46e7bea4076ae866eea5b4f3dc12096910a7e173",
    ),
  ],
)
