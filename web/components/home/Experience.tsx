import { experienceIntro, jobs } from "@/content/experience";
import { TagList } from "@/components/site/TagList";
import { Section } from "./Section";

export function Experience() {
    return (
        <Section id="experience" title="Experience" intro={experienceIntro} tone="surface">
            <ol className="flex flex-col">
                {jobs.map((job) => (
                    <li
                        key={`${job.org} ${job.role}`}
                        className="grid gap-x-8 gap-y-2 border-t border-line py-6 first:border-t-2 first:border-ink sm:grid-cols-[180px_1fr] lg:py-7"
                    >
                        <div className="flex flex-col gap-0.5 sm:col-start-2 sm:row-start-1">
                            <h3 className="text-lg font-semibold lg:text-xl">{job.role}</h3>
                            <p className="text-muted">{job.org}</p>
                        </div>

                        <p className="text-sm text-muted sm:col-start-1 sm:row-span-2 sm:row-start-1 sm:flex sm:flex-col sm:gap-0.5 sm:pt-1">
                            <span className="font-medium text-ink">{job.dates}</span>
                            <span aria-hidden="true" className="sm:hidden"> · </span>
                            <span>{job.kind}</span>
                        </p>

                        <div className="flex flex-col gap-3 sm:col-start-2 sm:row-start-2">
                            <p className="max-w-[640px] leading-relaxed text-ink-soft">{job.summary}</p>
                            <ul className="flex flex-col max-w-[680px] list-disc gap-1.5 pl-5 leading-relaxed text-ink-soft marker:text-muted">
                                {job.bullets.map((bullet) => (
                                    <li key={bullet}>{bullet}</li>
                                ))}
                            </ul>
                            {job.tags && <TagList tags={job.tags} />}
                        </div>
                    </li>
                ))}
            </ol>
        </Section>
    );
}