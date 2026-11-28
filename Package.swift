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
      url: "https://cdn.img.ly/packages/imgly/cesdk-swift/1.88.0-rc.0/IMGLYEngine-v1.88.0-rc.0.xcframework.zip",
      checksum: "22bf17145c70168de77e86c4993a56761d5451f46ac04eb3b0bb64f9c40ebc64",
    ),
  ],
)
