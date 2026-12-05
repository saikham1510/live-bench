import { certificates, certificatesIntro } from "@/content/certificates";
import { Section } from "./Section";

export function Certificates() {
    return (
        <Section id="certificates" title="Certificates" intro={certificatesIntro}>
            <ul className="flex max-w-[900px] flex-col border-t-2 border-ink">
                {certificates.map((certificate) => (
                    <li
                        key={certificate.name}
                        className="flex flex-col gap-0.5 border-b border-line-soft py-3 sm:flex-row sm:items-baseline sm:justify-between sm:gap-6 sm:py-3.5"
                    >
                        {certificate.href ? (
                            <a
                                href={certificate.href}
                                className="text-accent underline underline-offset-4 hover:text-accent-hover"
                            >
                                {certificate.name}
                            </a>
                        ) : (
                            <span>{certificate.name}</span>
                        )}
                        <span className="shrink-0 text-sm text-muted">
                            {certificate.issuer} · {certificate.date}
                        </span>
                    </li>
                ))}
            </ul>
        </Section>
    );
}