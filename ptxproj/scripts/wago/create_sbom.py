#!/usr/bin/env python3

"""Tool to create a Cyclone DX SBOM from PTXdist package info."""

from dataclasses import dataclass
from typing import List
import argparse
import uuid
import json
import os
import datetime

KNOWN_WAGO_PACKAGES = []
KNOWN_NONWAGO_PACKAGES = ["glibc", "libdpc31stack", "rc-once", "kernel-header",
    "flashxloader", "ldd", "locales", "barebox_mlo", "cifxtoolkit", "machine-id", "libdps",
    "kernel", "initmethod-bbinit", "docker", "usr-rootfs", "codesys3", "rootfs", "plchandler",
    "bareox", "gcclibs", "canopen"]

@dataclass
class Product:
    """Contains information of the product for which the SBOM is created."""
    name: str
    version: str

@dataclass
class PtxdistPackage:
    """Contains information of a PTXdist package."""
    name: str
    version: str
    license: str
    urls: List[str]

    def is_wago_package(self) -> bool:
        """Determines if the package is a WAGO package."""
        if self.name in KNOWN_WAGO_PACKAGES:
            return True
        if self.name in KNOWN_NONWAGO_PACKAGES:
            return False
        if len(self.urls) == 0:
            return True
        for url in self.urls:
            if "wago" in url:
                return True
            if "/local_src/" in url:
                return True
        return False

# pylint: disable-next=too-few-public-methods
class PtxdistPackageBuilder:
    """Builds PtxdistPackage instances."""
    name: str
    version: str
    license: str
    urls: List[str]

    def __init__(self):
        self.__clear()

    def __clear(self):
        self.name = ""
        self.version = ""
        self.license = ""
        self.urls = []

    def build(self) -> PtxdistPackage:
        """Builds a PtxdistPackage instance and clears the builder state."""
        package = PtxdistPackage(self.name, self.version, self.license, self.urls)
        self.__clear()
        return package

def is_spdx_expression(license_info: str, known_licenses: List[str]) -> bool:
    """Determines if the license info is a valid SPDX expression."""
    tokens = license_info.replace("(", " ").replace(")", " ").replace("AND", " ")\
        .replace("OR", " ").split()
    for token in tokens:
        if token not in known_licenses or token == "":
            return False
    return True

# pylint: disable-next=too-few-public-methods
class LicenseProvider:
    """Provides license information for SBOM components."""
    known_licenses: List[str]

    def __init__(self):
        script_dir = os.path.dirname(os.path.realpath(__file__))
        with open(os.path.join(script_dir, "known_licenses.txt"), "r", encoding="utf-8") as infile:
            self.known_licenses = [line.strip() for line in infile.readlines()]

    def add_licenses(self, component: dict, license_info: str):
        """Adds license information to a component based on the license info string."""
        if license_info in ["", "unknown"]:
            return
        if license_info in self.known_licenses:
            component["licenses"] = [{"license": {"id": license_info}}]
        elif is_spdx_expression(license_info, self.known_licenses):
            component["licenses"] = [{"expression": license_info}]
        else:
            component["licenses"] = [{"license": {"name": license_info}}]

def get_timestamp() -> str:
    """Returns the current timestamp in ISO 8601 format without UTC timezone indicator.

    Note that while UTC timezone indicator (trailing 'Z') is valid in ISO 8601, some
    tools get confused by it. Therefore, we omit it here to avoid potential issues.
    """
    now = datetime.datetime.now(tz=datetime.timezone.utc)
    return f"{now.year:04}-{now.month:02}-{now.day:02}T{now.hour:02}:{now.minute:02}:{now.second:02}"

def generate_bomref(package: PtxdistPackage) -> str:
    """Generates a bom-ref for a given package."""
    return f"{package.name}-{package.version}-{uuid.uuid4()}"

# pylint: disable-next=too-few-public-methods
class SbomPackage:
    """Represents a SBOM package with a reference to the original PTXdist package."""
    ptxdist_package: PtxdistPackage
    bomref: str

    def __init__(self, ptxdist_package: PtxdistPackage):
        self.ptxdist_package = ptxdist_package
        self.bomref = generate_bomref(ptxdist_package)

def get_sbom_packages(ptxdist_packages: List[PtxdistPackage]) -> List[SbomPackage]:
    """Converts PTXdist packages to SBOM packages."""
    sbom_packages = []
    for ptxdist_package in ptxdist_packages:
        sbom_package = SbomPackage(ptxdist_package)
        sbom_packages.append(sbom_package)
    return sbom_packages

def get_external_urls(urls: List[str]) -> List[str]:
    """Filters out internal or WAGO-specific URLs, returning only external URLs."""
    effective_urls = []
    for url in urls:
        if "wago" in url or url.startswith("file://") or url.startswith("/"):
            continue
        effective_urls.append(url)
    return effective_urls

def add_external_references(component: dict, urls: List[str]):
    """Adds external references to a component based on the provided URLs."""
    effective_urls = get_external_urls(urls)

    if len(effective_urls) == 0:
        return
    component["externalReferences"] = []
    for url in effective_urls:
        reference = {
            "type": "website",
            "url": url
        }
        component["externalReferences"].append(reference)

def add_purl(component: dict, package: PtxdistPackage):
    """Adds a Package URL (purl) to the component based on the package information."""
    if package.is_wago_package():
        component["purl"] = f"pkg:generic/wago/{package.name}@{package.version}"
        return
    urls = get_external_urls(package.urls)
    if len(urls) == 0:
        component["purl"] = f"pkg:generic/{package.name}@{package.version}"
        return
    url = urls[0]
    if url.startswith("https://github.com/"):
        parts = url[len("https://github.com/"):].split("/")
        if len(parts) >= 2:
            repo = parts[0]
            name = parts[1]
            component["purl"] = f"pkg:github/{repo}/{name}"
            return
    component["purl"] = f"pkg:generic/{package.name}@{package.version}?download_url={url}"


def generate_sbom(product: Product, sbom_packages: List[SbomPackage]):
    """Generates and prints the Cyclone DX SBOM as JSON."""
    license_provider = LicenseProvider()
    product_bomref = generate_bomref(PtxdistPackage(product.name, product.version, "", []))
    sbom = {
        "bomFormat": "CycloneDX",
        "specVersion": "1.6",
        "serialNumber": f"urn:uuid:{uuid.uuid4()}",
        "version": 1,
        "metadata": {
            "timestamp": f"{get_timestamp()}",
            "component": {
                "type": "firmware",
                "name": f"{product.name}",
                "version": f"{product.version}",
                "bom-ref": product_bomref,
                "manufacturer": {
                    "name": "WAGO GmbH & Co. KG",
                    "url": ["https://www.wago.com/"]
                },
                "supplier": {
                    "name": "WAGO GmbH & Co. KG",
                    "url": ["https://www.wago.com/"]
                }
            }
        },
        "components": [],
        "dependencies": [{
            "ref": product_bomref,
            "dependsOn": [pkg.bomref for pkg in sbom_packages]
        }]
    }
    for sbom_package in sbom_packages:
        component = {
            "type": "library",
            "name": sbom_package.ptxdist_package.name,
            "version": sbom_package.ptxdist_package.version,
            "bom-ref": sbom_package.bomref,
        }
        license_provider.add_licenses(component, sbom_package.ptxdist_package.license)
        add_purl(component, sbom_package.ptxdist_package)
        add_external_references(component, sbom_package.ptxdist_package.urls)
        sbom["components"].append(component)
    print(json.dumps(sbom, indent=2))

def parse_ptxdist_packageinfo(filename: str) -> List[PtxdistPackage]:
    """Parses PTXdist package information from a file."""
    packages = []
    with open(filename, "r", encoding="utf-8") as infile:
        builder = PtxdistPackageBuilder()
        for line in infile:
            line = line.strip()
            if line.startswith("package:"):
                builder.name = line.split(":", 1)[1].strip()
            elif line.startswith("version:"):
                builder.version = line.split(":", 1)[1].strip()
            elif line.startswith("license:"):
                builder.license = line.split(":", 1)[1].strip()
            elif line.startswith("url:"):
                builder.urls = line.split(":", 1)[1].strip().split(" ")
            elif line.startswith("finished target "):
                packages.append(builder.build())
    return packages

def main():
    """Main entry point for the SBOM generation script."""
    parser = argparse.ArgumentParser(description=\
        "Create a Cyclone DX SBOM file from PTXdist package info.")
    parser.add_argument("-p", "--product", help="Product name.", default="PFC200 G2")
    parser.add_argument("-v", "--version", help="Product version.", default="04.08.09(30)")
    parser.add_argument("infile", help="PTXdist package info.")
    args = parser.parse_args()

    product = Product(args.product, args.version)
    ptxdist_packages = parse_ptxdist_packageinfo(args.infile)
    sbom_packages = get_sbom_packages(ptxdist_packages)
    generate_sbom(product, sbom_packages)


if __name__ == "__main__":
    main()

# Tests

def test_is_spdx_expression():
    """Tests the is_spdx_expression function."""
    known_licenses = ["MIT", "GPL-2.0-only", "Apache-2.0", "BSD-3-Clause", "LGPL-2.1-or-later"]
    assert is_spdx_expression("MIT", known_licenses) is True
    assert is_spdx_expression("GPL-2.0-only OR MIT", known_licenses) is True
    assert is_spdx_expression("Apache-2.0 AND (MIT OR BSD-3-Clause)", known_licenses) is True
    assert is_spdx_expression("Unknown-License", known_licenses) is False
    assert is_spdx_expression("MIT AND Unknown-License", known_licenses) is False

def test_get_external_urls():
    """Tests the get_external_urls function."""
    urls = ["foo", "bar", "https://wago.com/foo", "file://local_src/foo", "/local_src/bar"]
    effective_urls = get_external_urls(urls)
    assert effective_urls == ["foo", "bar"]
